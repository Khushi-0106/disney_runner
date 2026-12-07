"""
organic_mesh.py - High-Precision Procedural Geometry Generator for Stylized 3D Characters.
Replaces blocky/Minecraft cuboids with smooth organic curved surfaces:
- UV Spheres and Ellipsoids for heads, cheeks, shoulders, and buns.
- Smooth Cylinders and Cone Frustums with interpolated radial normals for limbs, skirts, and costumes.
- Organic Capsules and Swept Lathes for flowy garments, dresses, and capes.
- Expressive Facial Features (almond eyes, pupils, eyebrows, stylized mouth/lips).
- Cascading hair tresses and braids.
All outputs are formatted as [x, y, z, r, g, b, nx, ny, nz] vertices compatible with OpenGL 3.3 Core Profile.
"""

from typing import List, Tuple, Sequence
import math
import numpy as np


def add_smooth_triangle(
    vertices: list,
    p1: Sequence[float],
    p2: Sequence[float],
    p3: Sequence[float],
    color: Sequence[float],
    n1: Sequence[float] = None,
    n2: Sequence[float] = None,
    n3: Sequence[float] = None
) -> None:
    """Appends a single triangle with smooth per-vertex normals."""
    if n1 is None or n2 is None or n3 is None:
        # Compute face normal
        v1 = np.array(p2) - np.array(p1)
        v2 = np.array(p3) - np.array(p1)
        n = np.cross(v1, v2)
        norm = np.linalg.norm(n)
        fn = (n / norm).tolist() if norm > 1e-6 else [0.0, 1.0, 0.0]
        n1 = n2 = n3 = fn

    r, g, b = float(color[0]), float(color[1]), float(color[2])
    vertices.extend([
        float(p1[0]), float(p1[1]), float(p1[2]), r, g, b, float(n1[0]), float(n1[1]), float(n1[2]),
        float(p2[0]), float(p2[1]), float(p2[2]), r, g, b, float(n2[0]), float(n2[1]), float(n2[2]),
        float(p3[0]), float(p3[1]), float(p3[2]), r, g, b, float(n3[0]), float(n3[1]), float(n3[2]),
    ])


def add_smooth_quad(
    vertices: list,
    p1: Sequence[float],
    p2: Sequence[float],
    p3: Sequence[float],
    p4: Sequence[float],
    color: Sequence[float],
    n1: Sequence[float] = None,
    n2: Sequence[float] = None,
    n3: Sequence[float] = None,
    n4: Sequence[float] = None
) -> None:
    """Appends a quad as two triangles with smooth per-vertex normals (p1->p2->p3 and p1->p3->p4)."""
    add_smooth_triangle(vertices, p1, p2, p3, color, n1, n2, n3)
    add_smooth_triangle(vertices, p1, p3, p4, color, n1, n3, n4)


def add_ellipsoid(
    vertices: list,
    center: Sequence[float],
    radii: Sequence[float],
    color: Sequence[float],
    rings: int = 10,
    sectors: int = 14
) -> None:
    """
    Constructs a smooth UV ellipsoid centered at `center` with half-extents (rx, ry, rz).
    Uses smooth per-vertex analytical normals.
    """
    cx, cy, cz = center
    rx, ry, rz = radii

    # Generate grid of points and normals
    grid = []
    norm_grid = []

    for i in range(rings + 1):
        phi = math.pi * float(i) / float(rings)  # 0 to pi
        sin_phi = math.sin(phi)
        cos_phi = math.cos(phi)

        ring_pts = []
        ring_norms = []
        for j in range(sectors + 1):
            theta = 2.0 * math.pi * float(j) / float(sectors)  # 0 to 2pi
            sin_theta = math.sin(theta)
            cos_theta = math.cos(theta)

            # Position
            x = cx + rx * sin_phi * cos_theta
            y = cy + ry * cos_phi
            z = cz + rz * sin_phi * sin_theta

            # Analytical ellipsoid normal
            nx = (sin_phi * cos_theta) / max(rx, 1e-4)
            ny = cos_phi / max(ry, 1e-4)
            nz = (sin_phi * sin_theta) / max(rz, 1e-4)
            n_len = math.sqrt(nx * nx + ny * ny + nz * nz)
            if n_len > 1e-6:
                nx /= n_len
                ny /= n_len
                nz /= n_len
            else:
                nx, ny, nz = 0.0, 1.0, 0.0

            ring_pts.append((x, y, z))
            ring_norms.append((nx, ny, nz))

        grid.append(ring_pts)
        norm_grid.append(ring_norms)

    # Stitch triangles
    for i in range(rings):
        for j in range(sectors):
            p1 = grid[i][j]
            p2 = grid[i + 1][j]
            p3 = grid[i + 1][j + 1]
            p4 = grid[i][j + 1]

            n1 = norm_grid[i][j]
            n2 = norm_grid[i + 1][j]
            n3 = norm_grid[i + 1][j + 1]
            n4 = norm_grid[i][j + 1]

            if i == 0:
                # Top cap
                add_smooth_triangle(vertices, p1, p2, p3, color, n1, n2, n3)
            elif i == rings - 1:
                # Bottom cap
                add_smooth_triangle(vertices, p1, p2, p4, color, n1, n2, n4)
            else:
                add_smooth_quad(vertices, p1, p2, p3, p4, color, n1, n2, n3, n4)


def add_sphere(
    vertices: list,
    center: Sequence[float],
    radius: float,
    color: Sequence[float],
    rings: int = 10,
    sectors: int = 14
) -> None:
    """Constructs a smooth UV sphere."""
    add_ellipsoid(vertices, center, (radius, radius, radius), color, rings, sectors)


def add_tapered_cylinder(
    vertices: list,
    p_bottom: Sequence[float],
    p_top: Sequence[float],
    r_bottom: float,
    r_top: float,
    color: Sequence[float],
    sectors: int = 14,
    capped_bottom: bool = True,
    capped_top: bool = True
) -> None:
    """
    Constructs a smooth conical frustum / cylinder between p_bottom and p_top
    with radii r_bottom and r_top. Perfect for organic limbs, sleeves, boots, and dresses.
    """
    p1 = np.array(p_bottom, dtype=np.float32)
    p2 = np.array(p_top, dtype=np.float32)
    axis = p2 - p1
    axis_len = np.linalg.norm(axis)
    if axis_len < 1e-6:
        return

    axis_dir = axis / axis_len

    # Pick an arbitrary perpendicular vector
    if abs(axis_dir[1]) < 0.9:
        perp1 = np.cross(axis_dir, np.array([0.0, 1.0, 0.0], dtype=np.float32))
    else:
        perp1 = np.cross(axis_dir, np.array([1.0, 0.0, 0.0], dtype=np.float32))
    perp1 = perp1 / np.linalg.norm(perp1)
    perp2 = np.cross(axis_dir, perp1)

    # Precalculate ring points and normals
    bot_pts = []
    top_pts = []
    normals = []

    slant = (r_bottom - r_top) / max(axis_len, 1e-4)

    for i in range(sectors + 1):
        angle = 2.0 * math.pi * float(i) / float(sectors)
        ca = math.cos(angle)
        sa = math.sin(angle)
        rad_dir = ca * perp1 + sa * perp2

        pb = p1 + r_bottom * rad_dir
        pt = p2 + r_top * rad_dir
        bot_pts.append(pb)
        top_pts.append(pt)

        # Smooth outward normal tilted by slant
        n = rad_dir + slant * axis_dir
        n_len = np.linalg.norm(n)
        if n_len > 1e-6:
            n = n / n_len
        normals.append(n)

    # Stitch side quads
    for i in range(sectors):
        b1 = bot_pts[i]
        b2 = bot_pts[i + 1]
        t2 = top_pts[i + 1]
        t1 = top_pts[i]

        nb1 = normals[i]
        nb2 = normals[i + 1]
        nt2 = normals[i + 1]
        nt1 = normals[i]

        add_smooth_quad(vertices, b1, b2, t2, t1, color, nb1, nb2, nt2, nt1)

    # Caps
    if capped_bottom and r_bottom > 1e-4:
        n_bot = (-axis_dir).tolist()
        for i in range(sectors):
            add_smooth_triangle(vertices, p1.tolist(), bot_pts[i + 1].tolist(), bot_pts[i].tolist(), color, n_bot, n_bot, n_bot)

    if capped_top and r_top > 1e-4:
        n_top = axis_dir.tolist()
        for i in range(sectors):
            add_smooth_triangle(vertices, p2.tolist(), top_pts[i].tolist(), top_pts[i + 1].tolist(), color, n_top, n_top, n_top)


def add_flared_skirt(
    vertices: list,
    waist_center: Sequence[float],
    hem_center: Sequence[float],
    r_waist: Tuple[float, float],
    r_hem: Tuple[float, float],
    color: Sequence[float],
    sectors: int = 16,
    pleats: int = 8,
    pleat_depth: float = 0.03
) -> None:
    """
    Constructs an organic Disney-style ballgown / gown with gentle fluting and pleats.
    r_waist = (rx, rz), r_hem = (rx, rz).
    """
    wx, wy, wz = waist_center
    hx, hy, hz = hem_center
    r_wx, r_wz = r_waist
    r_hx, r_hz = r_hem

    waist_pts = []
    hem_pts = []
    normals = []

    for i in range(sectors + 1):
        angle = 2.0 * math.pi * float(i) / float(sectors)
        ca = math.cos(angle)
        sa = math.sin(angle)
        pleat = math.sin(angle * pleats) * pleat_depth

        pw = [wx + (r_wx + pleat * 0.4) * ca, wy, wz + (r_wz + pleat * 0.4) * sa]
        ph = [hx + (r_hx + pleat) * ca, hy, hz + (r_hz + pleat) * sa]
        waist_pts.append(pw)
        hem_pts.append(ph)

        # Normal pointing outward and slightly up/down
        nx = ca
        ny = 0.2
        nz = sa
        nl = math.sqrt(nx * nx + ny * ny + nz * nz)
        normals.append([nx / nl, ny / nl, nz / nl])

    for i in range(sectors):
        b1, b2 = hem_pts[i], hem_pts[i + 1]
        t1, t2 = waist_pts[i], waist_pts[i + 1]
        n1, n2 = normals[i], normals[i + 1]
        add_smooth_quad(vertices, b1, b2, t2, t1, color, n1, n2, n2, n1)


def add_curved_strand(
    vertices: list,
    points: Sequence[Sequence[float]],
    radius: float,
    color: Sequence[float],
    sectors: int = 8
) -> None:
    """Creates a smooth tube following a sequence of 3D points (ideal for hair locks & braids)."""
    if len(points) < 2:
        return

    rings = []
    for idx, p in enumerate(points):
        p_curr = np.array(p, dtype=np.float32)
        if idx == 0:
            tangent = np.array(points[1], dtype=np.float32) - p_curr
        elif idx == len(points) - 1:
            tangent = p_curr - np.array(points[-2], dtype=np.float32)
        else:
            tangent = np.array(points[idx + 1], dtype=np.float32) - np.array(points[idx - 1], dtype=np.float32)

        t_len = np.linalg.norm(tangent)
        tangent = tangent / max(t_len, 1e-4)

        if abs(tangent[1]) < 0.9:
            v_perp = np.cross(tangent, np.array([0.0, 1.0, 0.0], dtype=np.float32))
        else:
            v_perp = np.cross(tangent, np.array([1.0, 0.0, 0.0], dtype=np.float32))
        v_perp = v_perp / max(np.linalg.norm(v_perp), 1e-4)
        v_bi = np.cross(tangent, v_perp)

        # Scale down radius slightly towards hair tip
        curr_r = radius * (1.0 - 0.45 * (float(idx) / float(len(points) - 1)))

        ring = []
        for s in range(sectors + 1):
            ang = 2.0 * math.pi * float(s) / float(sectors)
            disp = curr_r * (math.cos(ang) * v_perp + math.sin(ang) * v_bi)
            ring.append((p_curr + disp).tolist())
        rings.append(ring)

    for i in range(len(rings) - 1):
        for j in range(sectors):
            p1 = rings[i][j]
            p2 = rings[i][j + 1]
            p3 = rings[i + 1][j + 1]
            p4 = rings[i + 1][j]
            add_smooth_quad(vertices, p1, p2, p3, p4, color)


def add_disney_face(
    vertices: list,
    head_center: Sequence[float],
    head_radii: Sequence[float],
    eye_color: Sequence[float] = (0.2, 0.5, 0.9),
    lip_color: Sequence[float] = (0.9, 0.35, 0.4),
    eyebrow_color: Sequence[float] = (0.2, 0.15, 0.1),
    gender: str = "female",
    facing_z: float = -1.0
) -> None:
    """
    Sculpts expressive Disney stylized facial features directly on the head:
    facing_z: -1.0 when character runs towards -Z (front is -Z), +1.0 when facing +Z.
    """
    cx, cy, cz = head_center
    rx, ry, rz = head_radii

    eye_spacing = rx * 0.46
    eye_y = cy + ry * 0.08
    eye_z = cz + facing_z * (rz * 0.88)

    eye_rx = rx * 0.20 if gender == "female" else rx * 0.16
    eye_ry = ry * 0.18 if gender == "female" else ry * 0.13
    iris_r = eye_ry * 0.65

    white = (0.98, 0.98, 0.98)
    pupil = (0.05, 0.05, 0.06)

    dz = facing_z

    # Left Eye (from viewer perspective looking at face)
    add_ellipsoid(vertices, [cx - eye_spacing, eye_y, eye_z], [eye_rx, eye_ry, rz * 0.08], white, rings=6, sectors=8)
    add_ellipsoid(vertices, [cx - eye_spacing, eye_y, eye_z + dz * 0.015], [iris_r, iris_r, rz * 0.06], eye_color, rings=5, sectors=8)
    add_ellipsoid(vertices, [cx - eye_spacing, eye_y, eye_z + dz * 0.022], [iris_r * 0.45, iris_r * 0.45, rz * 0.04], pupil, rings=4, sectors=6)

    # Right Eye
    add_ellipsoid(vertices, [cx + eye_spacing, eye_y, eye_z], [eye_rx, eye_ry, rz * 0.08], white, rings=6, sectors=8)
    add_ellipsoid(vertices, [cx + eye_spacing, eye_y, eye_z + dz * 0.015], [iris_r, iris_r, rz * 0.06], eye_color, rings=5, sectors=8)
    add_ellipsoid(vertices, [cx + eye_spacing, eye_y, eye_z + dz * 0.022], [iris_r * 0.45, iris_r * 0.45, rz * 0.04], pupil, rings=4, sectors=6)

    # Eye glint sparkle highlights (glossy reflection in pupils)
    glint = (1.0, 1.0, 1.0)
    add_ellipsoid(vertices, [cx - eye_spacing + 0.02, eye_y + 0.02, eye_z + dz * 0.025], [iris_r * 0.25, iris_r * 0.25, rz * 0.03], glint, rings=3, sectors=5)
    add_ellipsoid(vertices, [cx + eye_spacing + 0.02, eye_y + 0.02, eye_z + dz * 0.025], [iris_r * 0.25, iris_r * 0.25, rz * 0.03], glint, rings=3, sectors=5)

    # Rosy Blushing Cheeks (cute soft pink blush under eyes)
    blush = (1.0, 0.54, 0.65)
    blush_y = eye_y - ry * 0.22
    add_ellipsoid(vertices, [cx - eye_spacing * 1.15, blush_y, eye_z + dz * 0.01], [rx * 0.22, ry * 0.12, rz * 0.08], blush, rings=5, sectors=7)
    add_ellipsoid(vertices, [cx + eye_spacing * 1.15, blush_y, eye_z + dz * 0.01], [rx * 0.22, ry * 0.12, rz * 0.08], blush, rings=5, sectors=7)

    # Arched Eyebrows
    brow_y = eye_y + eye_ry + 0.03
    for side in (-1.0, 1.0):
        bx = cx + side * eye_spacing
        b_pts = [
            [bx - side * 0.08, brow_y - 0.01, eye_z + dz * 0.02],
            [bx, brow_y + 0.018, eye_z + dz * 0.035],
            [bx + side * 0.08, brow_y + 0.005, eye_z + dz * 0.015]
        ]
        add_curved_strand(vertices, b_pts, radius=0.012, color=eyebrow_color, sectors=4)

    # Soft stylized nose
    nose_y = cy - ry * 0.14
    add_ellipsoid(vertices, [cx, nose_y, cz + dz * (rz * 0.98)], [rx * 0.10, ry * 0.10, rz * 0.12], (0.95, 0.78, 0.68), rings=5, sectors=7)

    # Stylized mouth / smile
    mouth_y = cy - ry * 0.42
    mouth_w = rx * 0.32
    add_ellipsoid(vertices, [cx, mouth_y, cz + dz * (rz * 0.90)], [mouth_w, ry * 0.08, rz * 0.08], lip_color, rings=5, sectors=8)
    for side in (-1.0, 1.0):
        add_ellipsoid(vertices, [cx + side * (mouth_w * 0.9), mouth_y + 0.015, cz + dz * (rz * 0.86)], [rx * 0.05, ry * 0.05, rz * 0.05], lip_color, rings=4, sectors=5)
