"""
scenery.py - 3D Environment Scenery and Prop Geometry Generators.
Creates rich, organic vertex arrays for stylized Disney-themed trees, flora,
roadside barriers, castles, lanterns, coral, and decorative elements.
Vertex layout: [Position (3), Color (3), Normal (3)]
"""

import math
from typing import Sequence, List
import numpy as np
from engine.organic_mesh import (
    add_smooth_quad, add_smooth_triangle, add_ellipsoid, add_sphere,
    add_tapered_cylinder, add_flared_skirt
)


def add_quad(
    vertices_list: list,
    p1: Sequence[float],
    p2: Sequence[float],
    p3: Sequence[float],
    p4: Sequence[float],
    color: Sequence[float],
    normal: Sequence[float] | None = None
) -> None:
    """Appends a quad as two triangles with computed or provided normal."""
    add_smooth_quad(vertices_list, p1, p2, p3, p4, color, normal, normal, normal, normal)


def add_box(
    vertices_list: list,
    min_corner: Sequence[float],
    max_corner: Sequence[float],
    color: Sequence[float]
) -> None:
    """Adds an axis-aligned box between min_corner and max_corner with proper face normals."""
    x0, y0, z0 = min_corner
    x1, y1, z1 = max_corner

    # Front (+Z)
    add_quad(vertices_list, [x0, y0, z1], [x1, y0, z1], [x1, y1, z1], [x0, y1, z1], color, [0.0, 0.0, 1.0])
    # Back (-Z)
    add_quad(vertices_list, [x1, y0, z0], [x0, y0, z0], [x0, y1, z0], [x1, y1, z0], color, [0.0, 0.0, -1.0])
    # Top (+Y)
    add_quad(vertices_list, [x0, y1, z1], [x1, y1, z1], [x1, y1, z0], [x0, y1, z0], color, [0.0, 1.0, 0.0])
    # Bottom (-Y)
    add_quad(vertices_list, [x0, y0, z0], [x1, y0, z0], [x1, y0, z1], [x0, y0, z1], color, [0.0, -1.0, 0.0])
    # Right (+X)
    add_quad(vertices_list, [x1, y0, z1], [x1, y0, z0], [x1, y1, z0], [x1, y1, z1], color, [1.0, 0.0, 0.0])
    # Left (-X)
    add_quad(vertices_list, [x0, y0, z0], [x0, y0, z1], [x0, y1, z1], [x0, y1, z0], color, [-1.0, 0.0, 0.0])


def add_tree(
    vertices_list: list,
    x: float,
    z: float,
    scale: float = 1.0,
    foliage_tint: Sequence[float] | None = None
) -> None:
    """
    Adds a stylized, organic Disney-style tree with a smooth tapered trunk
    and lush overlapping spherical/ellipsoidal foliage volumes.
    """
    trunk_color = [0.38, 0.24, 0.14]
    c1 = list(foliage_tint) if foliage_tint else [0.16, 0.52, 0.24]
    c2 = [min(1.0, c * 1.15) for c in c1]
    c3 = [min(1.0, c * 1.30) for c in c1]

    # Smooth cylindrical trunk with gentle taper
    r_base = 0.26 * scale
    r_top = 0.16 * scale
    trunk_h = 1.8 * scale
    add_tapered_cylinder(vertices_list, [x, 0.0, z], [x, trunk_h, z], r_base, r_top, trunk_color, sectors=10)

    # 3 overlapping organic foliage spheres creating a cloud-like storybook tree canopy
    # Main center canopy
    add_ellipsoid(vertices_list, [x, trunk_h + 0.8 * scale, z],
                  [1.1 * scale, 0.95 * scale, 1.1 * scale], c1, rings=8, sectors=12)
    # Upper highlight dome
    add_ellipsoid(vertices_list, [x + 0.15 * scale, trunk_h + 1.4 * scale, z - 0.1 * scale],
                  [0.85 * scale, 0.8 * scale, 0.85 * scale], c2, rings=8, sectors=12)
    # Flanking lobe
    add_ellipsoid(vertices_list, [x - 0.3 * scale, trunk_h + 0.9 * scale, z + 0.25 * scale],
                  [0.75 * scale, 0.7 * scale, 0.75 * scale], c3, rings=7, sectors=10)


def add_toadstool(
    vertices_list: list,
    x: float,
    z: float,
    scale: float = 1.0
) -> None:
    """Adds a smooth enchanted red fairytale mushroom with white dots and curved cap."""
    stalk_col = [0.94, 0.92, 0.86]
    cap_col = [0.88, 0.12, 0.15]
    spot_col = [0.98, 0.98, 0.98]

    # Stalk
    h = 0.7 * scale
    add_tapered_cylinder(vertices_list, [x, 0.0, z], [x, h, z], 0.15 * scale, 0.10 * scale, stalk_col, sectors=8)

    # Domed Cap
    add_ellipsoid(vertices_list, [x, h + 0.15 * scale, z],
                  [0.45 * scale, 0.30 * scale, 0.45 * scale], cap_col, rings=7, sectors=10)

    # White spots
    for dx, dz in [(-0.2, 0.0), (0.2, 0.0), (0.0, -0.2), (0.0, 0.2), (-0.12, -0.12), (0.12, 0.12)]:
        add_sphere(vertices_list, [x + dx * scale, h + 0.32 * scale, z + dz * scale], 0.05 * scale, spot_col, rings=4, sectors=6)


def add_coral_formation(
    vertices_list: list,
    x: float,
    z: float,
    scale: float = 1.0,
    color: Sequence[float] = (0.95, 0.45, 0.60)
) -> None:
    """Adds a branching organic coral reef structure with rounded tips."""
    base_col = list(color)
    tip_col = [min(1.0, c * 1.25) for c in base_col]

    # Central coral pillar
    h1 = 2.8 * scale
    add_tapered_cylinder(vertices_list, [x, 0.0, z], [x, h1, z], 0.35 * scale, 0.22 * scale, base_col, sectors=8)
    add_sphere(vertices_list, [x, h1, z], 0.24 * scale, tip_col, rings=5, sectors=8)

    # Branch 1 leaning left
    p_b1_start = [x, 1.0 * scale, z]
    p_b1_end = [x - 0.7 * scale, 2.2 * scale, z + 0.3 * scale]
    add_tapered_cylinder(vertices_list, p_b1_start, p_b1_end, 0.22 * scale, 0.15 * scale, base_col, sectors=6)
    add_sphere(vertices_list, p_b1_end, 0.18 * scale, tip_col, rings=5, sectors=8)

    # Branch 2 leaning right
    p_b2_start = [x, 1.4 * scale, z]
    p_b2_end = [x + 0.65 * scale, 2.5 * scale, z - 0.25 * scale]
    add_tapered_cylinder(vertices_list, p_b2_start, p_b2_end, 0.20 * scale, 0.14 * scale, base_col, sectors=6)
    add_sphere(vertices_list, p_b2_end, 0.16 * scale, tip_col, rings=5, sectors=8)


def add_lantern_post(
    vertices_list: list,
    x: float,
    z: float,
    scale: float = 1.0
) -> None:
    """Adds an ornate wooden Tangled festival lantern post with glowing lantern."""
    wood_col = [0.42, 0.28, 0.18]
    gold_col = [0.95, 0.82, 0.25]
    lantern_glow = [1.00, 0.92, 0.45]

    # Post
    h = 3.2 * scale
    add_tapered_cylinder(vertices_list, [x, 0.0, z], [x, h, z], 0.12 * scale, 0.09 * scale, wood_col, sectors=8)

    # Cross arm
    p_arm_start = [x, h - 0.3 * scale, z]
    p_arm_end = [x + 0.6 * scale, h - 0.1 * scale, z]
    add_tapered_cylinder(vertices_list, p_arm_start, p_arm_end, 0.06 * scale, 0.05 * scale, wood_col, sectors=6)

    # Hanging lantern
    lantern_center = [x + 0.55 * scale, h - 0.65 * scale, z]
    add_ellipsoid(vertices_list, lantern_center, [0.22 * scale, 0.28 * scale, 0.22 * scale], lantern_glow, rings=6, sectors=8)
    add_box(vertices_list, [lantern_center[0] - 0.08 * scale, lantern_center[1] + 0.26 * scale, lantern_center[2] - 0.08 * scale],
            [lantern_center[0] + 0.08 * scale, lantern_center[1] + 0.34 * scale, lantern_center[2] + 0.08 * scale], gold_col)


def add_guardrail(
    vertices_list: list,
    x: float,
    z_start: float,
    z_end: float,
    base_y: float = 0.25,
    num_posts: int = 4
) -> None:
    """Builds a roadside barrier guardrail running from z_start to z_end at coordinate x."""
    post_col = [0.48, 0.50, 0.54]
    beam_col = [0.68, 0.70, 0.75]
    beam_h = 0.18
    beam_d = 0.06
    post_w = 0.07

    # Continuous horizontal beams
    add_box(vertices_list, [x - beam_d, base_y + 0.22, min(z_start, z_end)],
            [x + beam_d, base_y + 0.22 + beam_h, max(z_start, z_end)], beam_col)
    add_box(vertices_list, [x - beam_d, base_y + 0.48, min(z_start, z_end)],
            [x + beam_d, base_y + 0.48 + beam_h, max(z_start, z_end)], beam_col)

    # Support posts
    for i in range(num_posts):
        t = float(i) / float(max(1, num_posts - 1))
        pz = z_start + t * (z_end - z_start)
        add_box(vertices_list, [x - post_w, base_y, pz - post_w],
                [x + post_w, base_y + 0.70, pz + post_w], post_col)
