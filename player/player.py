"""
player.py - High-Fidelity 3D Disney Hero/Heroine Player Entities.
Replaces blocky/Minecraft geometric primitives with smooth, organic,
distinct Disney characters:
 0. Cinderella: Flared royal ballgown, sweet expressive face, blonde updo bun, glass slippers.
 1. Snow White: Blue bodice, standup white collar, red ribbon bow on black bob hair, yellow gown.
 2. Aladdin: Athletic physique, open purple bolero vest, red fez cap, baggy white harem pants.
 3. Rapunzel: Lavender corset dress with pink ribbon lacing, massive cascading golden flower braid.
 4. Simba: Athletic feline quadruped lion anatomy, amber eyes, majestic chestnut mane, tufted tail.
 5. Ariel: Shimmering purple seashell top, flowing crimson hair, emerald scaled mermaid fin.
 6. Peter Pan: Forest green jagged tunic, feathered cap, leather dagger scabbard, woodland boots.
 7. Elsa: Shimmering ice-blue coronation gown, sheer capelet, platinum blonde French braid.
"""

from typing import List, Tuple, Sequence, Optional
import numpy as np
import pyrr
from config import settings
from engine.mesh import Mesh, VertexAttribute
from engine.shader import ShaderProgram
from engine.camera import Camera
from engine.renderer import Renderer
from engine.organic_mesh import (
    add_ellipsoid, add_sphere, add_tapered_cylinder, add_flared_skirt,
    add_curved_strand, add_disney_face
)
from player.movement import PlayerMovement
from player.animation import PlayerAnimation


def _attrs():
    return [
        VertexAttribute(location=0, size=3),
        VertexAttribute(location=1, size=3),
        VertexAttribute(location=2, size=3)
    ]


def _mesh(vertices: list) -> Mesh:
    arr = np.array(vertices, dtype=np.float32)
    return Mesh(vertices=arr, attributes=_attrs())


# =============================================================================
# 1. RUNNER TORSO MESH FACTORY (ORGANIC 3D SILHOUETTES & CLOTHING)
# =============================================================================

def create_runner_torso(world_idx: int, world_config) -> Mesh:
    vertices = []
    jk = list(world_config.runner_jacket)
    ac = list(world_config.runner_accent)
    sk = list(world_config.runner_skin)
    gold = [0.96, 0.82, 0.22]
    white = [0.96, 0.96, 0.98]

    if world_idx == 0:
        # Cinderella: Gown-inspired bodice + flared bell skirt with folds
        # Torso core
        add_tapered_cylinder(vertices, [0.0, 0.12, 0.0], [0.0, 0.60, 0.0], 0.18, 0.22, jk, sectors=12)
        # Silver/White sweetheart center bodice panel
        add_ellipsoid(vertices, [0.0, 0.38, -0.15], [0.12, 0.18, 0.06], white, rings=6, sectors=8)
        # Flared peplum gown puffs around hips
        add_ellipsoid(vertices, [-0.22, 0.12, 0.0], [0.10, 0.09, 0.14], [c * 1.15 for c in jk], rings=6, sectors=8)
        add_ellipsoid(vertices, [ 0.22, 0.12, 0.0], [0.10, 0.09, 0.14], [c * 1.15 for c in jk], rings=6, sectors=8)
        # Delicate black velvet choker
        add_tapered_cylinder(vertices, [0.0, 0.58, 0.0], [0.0, 0.64, 0.0], 0.09, 0.09, [0.12, 0.10, 0.14], sectors=8)

    elif world_idx == 1:
        # Snow White: Royal blue bodice, yellow waist trim, high white standup collar behind neck (+Z)
        blue = [0.16, 0.28, 0.72]
        yellow = [0.96, 0.86, 0.20]
        red = [0.85, 0.12, 0.15]
        add_tapered_cylinder(vertices, [0.0, 0.12, 0.0], [0.0, 0.58, 0.0], 0.18, 0.22, blue, sectors=12)
        # Yellow front laced ribbon trim
        add_tapered_cylinder(vertices, [0.0, 0.12, -0.16], [0.0, 0.56, -0.16], 0.02, 0.02, yellow, sectors=6)
        # Tall white standing fan collar behind neck (+Z)
        collar_pts = [[-0.22, 0.52, 0.06], [0.0, 0.76, 0.16], [0.22, 0.52, 0.06]]
        add_curved_strand(vertices, collar_pts, radius=0.04, color=white, sectors=6)

    elif world_idx == 2:
        # Aladdin: Athletic chest with open purple bolero vest and crimson cummerbund sash
        purple = [0.44, 0.15, 0.54]
        crimson = [0.85, 0.14, 0.16]
        # Athletic muscular chest
        add_ellipsoid(vertices, [0.0, 0.38, 0.0], [0.20, 0.22, 0.14], sk, rings=8, sectors=12)
        # Open vest flaps
        add_ellipsoid(vertices, [-0.16, 0.38, 0.0], [0.08, 0.24, 0.15], purple, rings=6, sectors=8)
        add_ellipsoid(vertices, [ 0.16, 0.38, 0.0], [0.08, 0.24, 0.15], purple, rings=6, sectors=8)
        # Crimson sash belt around waist
        add_tapered_cylinder(vertices, [0.0, 0.08, 0.0], [0.0, 0.18, 0.0], 0.22, 0.20, crimson, sectors=10)

    elif world_idx == 3:
        # Rapunzel: Bavarian lavender corset with criss-crossed pink ribbon laces and gold embroidery
        lavender = [0.65, 0.44, 0.78]
        pink = [0.95, 0.58, 0.72]
        add_tapered_cylinder(vertices, [0.0, 0.12, 0.0], [0.0, 0.60, 0.0], 0.18, 0.21, lavender, sectors=12)
        # Pink sweetheart corset center
        add_ellipsoid(vertices, [0.0, 0.38, -0.14], [0.11, 0.16, 0.06], pink, rings=6, sectors=8)
        # Gold filigree waist band
        add_tapered_cylinder(vertices, [0.0, 0.08, 0.0], [0.0, 0.14, 0.0], 0.20, 0.19, gold, sectors=10)

    elif world_idx == 4:
        # Simba: Feline muscular quadruped torso with golden fur and magnificent red-brown mane
        gold_fur = [0.90, 0.72, 0.32]
        mane_col = [0.65, 0.28, 0.10]
        cream = [0.96, 0.90, 0.75]
        # Main athletic torso
        add_ellipsoid(vertices, [0.0, 0.35, 0.0], [0.22, 0.26, 0.24], gold_fur, rings=8, sectors=12)
        # Cream underbelly bib
        add_ellipsoid(vertices, [0.0, 0.30, -0.15], [0.12, 0.18, 0.08], cream, rings=6, sectors=8)
        # Voluminous mane ruff framing neck & shoulders
        add_ellipsoid(vertices, [0.0, 0.55, 0.0], [0.28, 0.20, 0.26], mane_col, rings=8, sectors=12)
        # Dynamic feline tail extending behind (+Z)
        tail_pts = [[0.0, 0.22, 0.18], [0.0, 0.36, 0.36], [0.0, 0.50, 0.46], [0.0, 0.58, 0.40]]
        add_curved_strand(vertices, tail_pts, radius=0.035, color=gold_fur, sectors=6)
        add_sphere(vertices, [0.0, 0.58, 0.40], 0.07, mane_col, rings=5, sectors=6)

    elif world_idx == 5:
        # Ariel: Shimmering purple seashell top + emerald green scaled waist
        seashell_purple = [0.68, 0.35, 0.82]
        scale_green = [0.12, 0.68, 0.62]
        # Contoured midriff
        add_tapered_cylinder(vertices, [0.0, 0.12, 0.0], [0.0, 0.58, 0.0], 0.17, 0.20, sk, sectors=10)
        # Organic seashell cups
        add_ellipsoid(vertices, [-0.10, 0.42, -0.14], [0.09, 0.09, 0.07], seashell_purple, rings=6, sectors=8)
        add_ellipsoid(vertices, [ 0.10, 0.42, -0.14], [0.09, 0.09, 0.07], seashell_purple, rings=6, sectors=8)
        # Emerald scaled waistband
        add_tapered_cylinder(vertices, [0.0, 0.08, 0.0], [0.0, 0.18, 0.0], 0.20, 0.18, scale_green, sectors=10)

    elif world_idx == 6:
        # Peter Pan: Forest green jagged tunic with brown leather belt & golden dagger
        forest_green = [0.18, 0.54, 0.24]
        leather = [0.42, 0.28, 0.16]
        add_tapered_cylinder(vertices, [0.0, 0.12, 0.0], [0.0, 0.60, 0.0], 0.20, 0.22, forest_green, sectors=12)
        # V-neck chest skin accent
        add_ellipsoid(vertices, [0.0, 0.52, -0.14], [0.08, 0.08, 0.05], sk, rings=5, sectors=6)
        # Leather belt
        add_tapered_cylinder(vertices, [0.0, 0.12, 0.0], [0.0, 0.18, 0.0], 0.22, 0.21, leather, sectors=10)
        # Gold dagger on hip
        add_ellipsoid(vertices, [0.22, 0.15, -0.05], [0.04, 0.12, 0.04], gold, rings=4, sectors=6)

    else:
        # Elsa: Shimmering ice-blue coronation gown with sheer crystalline capelet
        ice_blue = [0.58, 0.86, 0.98]
        crystal_frost = [0.82, 0.94, 1.00]
        capelet = [0.72, 0.90, 1.00]
        add_tapered_cylinder(vertices, [0.0, 0.12, 0.0], [0.0, 0.60, 0.0], 0.18, 0.21, ice_blue, sectors=12)
        # Sweetheart crystalline bodice
        add_ellipsoid(vertices, [0.0, 0.38, -0.13], [0.11, 0.16, 0.06], crystal_frost, rings=6, sectors=8)
        # Translucent crystalline capelet flowing behind (+Z)
        cape_pts = [[-0.24, 0.54, 0.04], [0.0, 0.48, 0.16], [0.24, 0.54, 0.04]]
        add_curved_strand(vertices, cape_pts, radius=0.035, color=capelet, sectors=6)
        add_ellipsoid(vertices, [0.0, 0.35, 0.18], [0.24, 0.20, 0.08], capelet, rings=6, sectors=8)

    return _mesh(vertices)


# =============================================================================
# 2. RUNNER HEAD MESH FACTORY (ORGANIC DISNEY FACES, HAIR & ACCESSORIES)
# =============================================================================

def create_runner_head(world_idx: int, world_config) -> Mesh:
    vertices = []
    sk = list(world_config.runner_skin)
    hr = list(world_config.runner_hair)
    ac = list(world_config.runner_accent)
    gold = [0.96, 0.82, 0.22]

    # Base Organic Head (ellipsoid centered at [0.0, 0.16, 0.0] with radii [0.16, 0.18, 0.16])
    head_c = [0.0, 0.16, 0.0]
    head_r = [0.16, 0.18, 0.16]
    add_ellipsoid(vertices, head_c, head_r, sk, rings=10, sectors=14)

    # Sculpt Expressive Disney Face on front (-Z face)
    gender = "male" if world_idx in (2, 6) else "female"
    eye_col = (0.2, 0.55, 0.88) if world_idx in (0, 7) else ((0.18, 0.65, 0.35) if world_idx in (3, 5) else (0.35, 0.22, 0.12))
    add_disney_face(vertices, head_c, head_r, eye_color=eye_col, gender=gender, facing_z=-1.0)

    if world_idx == 0:
        # Cinderella: Elegant blonde swept chignon bun + light blue satin headband
        # Hair volume over scalp
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.18, 0.16, 0.18], hr, rings=8, sectors=12)
        # High elegant round ballerina bun
        add_sphere(vertices, [0.0, 0.38, 0.08], 0.12, [min(1.0, c * 1.1) for c in hr], rings=8, sectors=10)
        # Blue satin headband
        band_pts = [[-0.17, 0.20, -0.04], [0.0, 0.32, -0.06], [0.17, 0.20, -0.04]]
        add_curved_strand(vertices, band_pts, radius=0.022, color=ac, sectors=6)
        # Diamond gem at center of headband
        add_sphere(vertices, [0.0, 0.32, -0.08], 0.025, [0.95, 0.98, 1.0], rings=4, sectors=6)

    elif world_idx == 1:
        # Snow White: Jet-black bob hairstyle curling softly inward + bright red ribbon bow
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.19, 0.16, 0.18], hr, rings=8, sectors=12)
        # Side bob curls framing cheeks
        add_ellipsoid(vertices, [-0.17, 0.12, -0.02], [0.06, 0.12, 0.10], hr, rings=6, sectors=8)
        add_ellipsoid(vertices, [ 0.17, 0.12, -0.02], [0.06, 0.12, 0.10], hr, rings=6, sectors=8)
        # Red ribbon bow on top
        add_ellipsoid(vertices, [-0.06, 0.35, -0.04], [0.05, 0.04, 0.04], ac, rings=5, sectors=6)
        add_ellipsoid(vertices, [ 0.06, 0.35, -0.04], [0.05, 0.04, 0.04], ac, rings=5, sectors=6)
        add_sphere(vertices, [0.0, 0.35, -0.04], 0.03, [0.70, 0.08, 0.10], rings=4, sectors=6)

    elif world_idx == 2:
        # Aladdin: Thick tousled black hair with wind-swept front bang + iconic tilted red fez
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.18, 0.16, 0.18], hr, rings=8, sectors=12)
        # Front hair swoop
        add_ellipsoid(vertices, [0.0, 0.28, -0.15], [0.12, 0.07, 0.08], hr, rings=6, sectors=8)
        # Tilted red Fez hat
        add_tapered_cylinder(vertices, [0.06, 0.32, 0.0], [0.08, 0.45, 0.02], 0.08, 0.065, [0.85, 0.12, 0.15], sectors=8)
        # Gold tassel dangling
        add_sphere(vertices, [0.12, 0.42, 0.06], 0.025, gold, rings=4, sectors=6)

    elif world_idx == 3:
        # Rapunzel: Cascading golden hair with massive 10-foot braid draped down back (+Z)
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.18, 0.16, 0.18], hr, rings=8, sectors=12)
        # Cascading thick floral braid swinging down the back (+Z)
        braid_pts = [
            [0.0, 0.26, 0.16], [0.05, 0.10, 0.22], [-0.04, -0.08, 0.25],
            [0.06, -0.25, 0.28], [-0.02, -0.42, 0.26], [0.04, -0.60, 0.24]
        ]
        add_curved_strand(vertices, braid_pts, radius=0.065, color=hr, sectors=8)
        # Flower clips woven into braid
        add_sphere(vertices, [0.06, 0.10, 0.27], 0.035, [0.95, 0.40, 0.70], rings=4, sectors=6)
        add_sphere(vertices, [-0.05, -0.10, 0.29], 0.035, [0.95, 0.85, 0.30], rings=4, sectors=6)
        add_sphere(vertices, [0.07, -0.30, 0.31], 0.032, [0.40, 0.80, 0.95], rings=4, sectors=6)

    elif world_idx == 4:
        # Simba: Sculpted feline head, amber eyes, rounded ears, whiskered snout, mane
        gold_fur = [0.90, 0.72, 0.32]
        mane_col = [0.65, 0.28, 0.10]
        # Rounded lion head
        add_sphere(vertices, [0.0, 0.18, 0.0], 0.18, gold_fur, rings=8, sectors=12)
        # Muzzle & whiskered nose
        add_ellipsoid(vertices, [0.0, 0.12, -0.15], [0.09, 0.08, 0.10], [0.96, 0.88, 0.72], rings=6, sectors=8)
        add_sphere(vertices, [0.0, 0.15, -0.22], 0.035, [0.25, 0.12, 0.10], rings=4, sectors=6)
        # Perked rounded lion ears
        add_ellipsoid(vertices, [-0.14, 0.32, 0.0], [0.05, 0.07, 0.03], gold_fur, rings=5, sectors=6)
        add_ellipsoid(vertices, [ 0.14, 0.32, 0.0], [0.05, 0.07, 0.03], gold_fur, rings=5, sectors=6)
        # Lion head mane crown
        add_ellipsoid(vertices, [0.0, 0.25, 0.08], [0.22, 0.14, 0.18], mane_col, rings=7, sectors=10)

    elif world_idx == 5:
        # Ariel: Voluminous sweeping crimson hair locks + lavender starfish hairclip
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.20, 0.18, 0.20], hr, rings=8, sectors=12)
        # Sweeping front wave bang
        bang_pts = [[-0.12, 0.26, -0.12], [0.0, 0.34, -0.18], [0.14, 0.22, -0.14]]
        add_curved_strand(vertices, bang_pts, radius=0.05, color=hr, sectors=6)
        # Long flowing locks down both sides
        lock_l = [[-0.18, 0.20, 0.0], [-0.22, 0.0, 0.08], [-0.18, -0.22, 0.12]]
        lock_r = [[ 0.18, 0.20, 0.0], [ 0.22, 0.0, 0.08], [ 0.18, -0.22, 0.12]]
        add_curved_strand(vertices, lock_l, radius=0.05, color=hr, sectors=6)
        add_curved_strand(vertices, lock_r, radius=0.05, color=hr, sectors=6)
        # Starfish hairpin
        add_sphere(vertices, [0.16, 0.26, -0.10], 0.04, [0.45, 0.85, 0.90], rings=5, sectors=6)

    elif world_idx == 6:
        # Peter Pan: Spiky auburn hair + Robin Hood pointed alpine cap with tall red feather
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.18, 0.16, 0.18], hr, rings=8, sectors=12)
        # Pointed green cap
        cap_green = [0.18, 0.54, 0.24]
        add_tapered_cylinder(vertices, [0.0, 0.26, 0.0], [0.0, 0.44, 0.06], 0.19, 0.06, cap_green, sectors=10)
        # Tall scarlet feather on left side
        feather_pts = [[-0.14, 0.32, 0.04], [-0.16, 0.48, 0.08], [-0.14, 0.62, 0.12]]
        add_curved_strand(vertices, feather_pts, radius=0.022, color=[0.90, 0.12, 0.15], sectors=4)

    else:
        # Elsa: Platinum blonde hair with side swept thick French braid over left shoulder
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.18, 0.16, 0.18], hr, rings=8, sectors=12)
        # Voluminous French braid swept over left shoulder
        braid_pts = [
            [-0.08, 0.22, 0.12], [-0.18, 0.10, 0.06], [-0.20, -0.06, -0.04],
            [-0.18, -0.24, -0.08], [-0.16, -0.42, -0.06]
        ]
        add_curved_strand(vertices, braid_pts, radius=0.055, color=hr, sectors=8)
        # Crystalline snowflake hairpin
        add_sphere(vertices, [0.12, 0.26, -0.12], 0.035, [0.90, 0.98, 1.0], rings=5, sectors=6)

    return _mesh(vertices)


# =============================================================================
# 3. RUNNER ARMS MESH FACTORY (SMOOTH TAPERED LIMBS & MODELED HANDS)
# =============================================================================

def create_runner_arm(world_idx: int, world_config) -> Mesh:
    vertices = []
    jk = list(world_config.runner_jacket)
    sk = list(world_config.runner_skin)
    ac = list(world_config.runner_accent)

    # Shoulder deltoid joint sphere
    add_sphere(vertices, [0.0, 0.0, 0.0], 0.09, jk if world_idx != 2 else sk, rings=6, sectors=8)

    if world_idx == 2:  # Aladdin: muscular bare arm with gold wrist cuff
        add_tapered_cylinder(vertices, [0.0, -0.28, 0.0], [0.0, 0.0, 0.0], 0.065, 0.08, sk, sectors=8)
        # Elbow joint
        add_sphere(vertices, [0.0, -0.28, 0.0], 0.065, sk, rings=5, sectors=6)
        # Forearm
        add_tapered_cylinder(vertices, [0.0, -0.48, 0.0], [0.0, -0.28, 0.0], 0.055, 0.065, sk, sectors=8)
        # Gold wrist bracelet
        add_tapered_cylinder(vertices, [0.0, -0.48, 0.0], [0.0, -0.44, 0.0], 0.065, 0.065, [0.95, 0.82, 0.22], sectors=8)
        # Sculpted hand
        add_ellipsoid(vertices, [0.0, -0.54, 0.0], [0.045, 0.07, 0.035], sk, rings=5, sectors=6)

    elif world_idx == 4:  # Simba: feline foreleg with golden fur and paw pads
        add_tapered_cylinder(vertices, [0.0, -0.28, 0.0], [0.0, 0.0, 0.0], 0.075, 0.09, jk, sectors=8)
        add_sphere(vertices, [0.0, -0.28, 0.0], 0.075, jk, rings=5, sectors=6)
        add_tapered_cylinder(vertices, [0.0, -0.48, 0.0], [0.0, -0.28, 0.0], 0.065, 0.075, jk, sectors=8)
        # Paw
        add_ellipsoid(vertices, [0.0, -0.54, -0.02], [0.065, 0.06, 0.08], [0.96, 0.88, 0.65], rings=5, sectors=7)

    elif world_idx == 1:  # Snow White: slashed puff sleeve + fair skin forearm
        # Puffed royal blue shoulder ball
        add_sphere(vertices, [0.0, -0.10, 0.0], 0.11, [0.18, 0.32, 0.75], rings=7, sectors=10)
        # Red teardrop sleeve slashes
        add_sphere(vertices, [0.0, -0.10, -0.10], 0.04, [0.85, 0.12, 0.15], rings=4, sectors=6)
        # Forearm
        add_tapered_cylinder(vertices, [0.0, -0.48, 0.0], [0.0, -0.18, 0.0], 0.055, 0.065, sk, sectors=8)
        add_ellipsoid(vertices, [0.0, -0.54, 0.0], [0.045, 0.065, 0.035], sk, rings=5, sectors=6)

    else:  # Standard sleeved arm with contoured hand
        add_tapered_cylinder(vertices, [0.0, -0.28, 0.0], [0.0, 0.0, 0.0], 0.065, 0.08, jk, sectors=8)
        add_sphere(vertices, [0.0, -0.28, 0.0], 0.065, jk, rings=5, sectors=6)
        add_tapered_cylinder(vertices, [0.0, -0.48, 0.0], [0.0, -0.28, 0.0], 0.055, 0.065, jk, sectors=8)
        # Hand with skin tone
        add_ellipsoid(vertices, [0.0, -0.54, 0.0], [0.045, 0.065, 0.035], sk, rings=5, sectors=6)

    return _mesh(vertices)


# =============================================================================
# 4. RUNNER LEGS MESH FACTORY (SMOOTH TAPERED LIMBS & MODELED FOOTWEAR)
# =============================================================================

def create_runner_leg(world_idx: int, world_config) -> Mesh:
    vertices = []
    pt = list(world_config.runner_pants)
    sh = list(world_config.runner_shoes)
    sk = list(world_config.runner_skin)

    # Hip joint sphere
    add_sphere(vertices, [0.0, 0.0, 0.0], 0.09, pt, rings=5, sectors=8)

    if world_idx == 0:
        # Cinderella: Gown leggings with sparkling glass slippers
        glass = [0.85, 0.95, 1.00]
        # Thigh & Knee
        add_tapered_cylinder(vertices, [0.0, -0.36, 0.0], [0.0, 0.0, 0.0], 0.075, 0.09, pt, sectors=8)
        add_sphere(vertices, [0.0, -0.36, 0.0], 0.075, pt, rings=5, sectors=6)
        # Calf
        add_tapered_cylinder(vertices, [0.0, -0.66, 0.0], [0.0, -0.36, 0.0], 0.06, 0.075, pt, sectors=8)
        # Glass Slipper with delicate toe
        add_ellipsoid(vertices, [0.0, -0.72, -0.06], [0.065, 0.05, 0.12], glass, rings=6, sectors=8)
        # Crystal heart accent on toe
        add_sphere(vertices, [0.0, -0.70, -0.14], 0.025, [1.0, 1.0, 1.0], rings=4, sectors=6)

    elif world_idx == 2:
        # Aladdin: Billowing puffy white harem pants gathered at ankle & curled golden slippers
        # Puffy thigh
        add_ellipsoid(vertices, [0.0, -0.22, 0.0], [0.12, 0.18, 0.12], pt, rings=6, sectors=10)
        # Puffy calf gathered at ankle
        add_ellipsoid(vertices, [0.0, -0.52, 0.0], [0.11, 0.16, 0.11], pt, rings=6, sectors=10)
        # Curled toe Arabian slipper
        add_ellipsoid(vertices, [0.0, -0.72, -0.04], [0.065, 0.05, 0.11], sh, rings=6, sectors=8)
        # Pointed curl at tip of toe
        curl_pts = [[0.0, -0.72, -0.12], [0.0, -0.68, -0.18], [0.0, -0.64, -0.15]]
        add_curved_strand(vertices, curl_pts, radius=0.025, color=[0.95, 0.82, 0.22], sectors=4)

    elif world_idx == 4:
        # Simba: Feline muscular hind leg with digitigrade paws & claws
        lion_fur = [0.90, 0.72, 0.32]
        add_tapered_cylinder(vertices, [0.0, -0.34, 0.0], [0.0, 0.0, 0.0], 0.08, 0.095, lion_fur, sectors=8)
        add_sphere(vertices, [0.0, -0.34, 0.0], 0.08, lion_fur, rings=5, sectors=6)
        add_tapered_cylinder(vertices, [0.0, -0.66, 0.0], [0.0, -0.34, 0.0], 0.065, 0.08, lion_fur, sectors=8)
        # Padded paw
        add_ellipsoid(vertices, [0.0, -0.72, -0.05], [0.075, 0.05, 0.11], [0.96, 0.88, 0.65], rings=5, sectors=8)
        # Dark claws
        for cx in [-0.04, 0.0, 0.04]:
            add_sphere(vertices, [cx, -0.72, -0.14], 0.018, [0.20, 0.15, 0.12], rings=3, sectors=4)

    elif world_idx == 5:
        # Ariel: Scaled emerald mermaid fin leggings with fin flukes
        scale_green = [0.12, 0.68, 0.62]
        fin_light = [0.35, 0.88, 0.80]
        add_tapered_cylinder(vertices, [0.0, -0.34, 0.0], [0.0, 0.0, 0.0], 0.075, 0.09, scale_green, sectors=8)
        add_sphere(vertices, [0.0, -0.34, 0.0], 0.075, scale_green, rings=5, sectors=6)
        add_tapered_cylinder(vertices, [0.0, -0.66, 0.0], [0.0, -0.34, 0.0], 0.06, 0.075, scale_green, sectors=8)
        # Fin fluke foot
        add_ellipsoid(vertices, [0.0, -0.72, -0.04], [0.07, 0.04, 0.13], scale_green, rings=5, sectors=8)
        add_ellipsoid(vertices, [0.0, -0.70, 0.10], [0.10, 0.03, 0.08], fin_light, rings=4, sectors=6)

    else:
        # Standard sleek trousers with sculpted shoes
        add_tapered_cylinder(vertices, [0.0, -0.36, 0.0], [0.0, 0.0, 0.0], 0.075, 0.09, pt, sectors=8)
        add_sphere(vertices, [0.0, -0.36, 0.0], 0.075, pt, rings=5, sectors=6)
        add_tapered_cylinder(vertices, [0.0, -0.66, 0.0], [0.0, -0.36, 0.0], 0.06, 0.075, pt, sectors=8)
        # Modeled shoe / boot
        add_ellipsoid(vertices, [0.0, -0.72, -0.05], [0.065, 0.055, 0.12], sh, rings=6, sectors=8)

    return _mesh(vertices)


# =============================================================================
# 5. COMPLETE PLAYER ENTITY INTEGRATION
# =============================================================================

class Player:
    """3D Player Character Entity supporting 8 highly distinctive, organic Disney Runners."""

    def __init__(self):
        self.movement = PlayerMovement()
        self.animation = PlayerAnimation()
        self.world_index = 0

        # Create initial meshes for World 0 (Cinderella)
        from worlds.world_config import get_world
        self._build_for_world(0, get_world(0))

    def _build_for_world(self, world_idx: int, world_config) -> None:
        self.world_index = world_idx
        self.mesh_torso     = create_runner_torso(world_idx, world_config)
        self.mesh_head      = create_runner_head(world_idx, world_config)
        self.mesh_arm_left  = create_runner_arm(world_idx, world_config)
        self.mesh_arm_right = create_runner_arm(world_idx, world_config)
        self.mesh_leg_left  = create_runner_leg(world_idx, world_config)
        self.mesh_leg_right = create_runner_leg(world_idx, world_config)

    def apply_world_config(self, world_config) -> None:
        """Dynamically morphs character geometry and appearance to new Disney runner."""
        self._delete_meshes()
        self._build_for_world(world_config.index, world_config)
        print(f"[PLAYER] Re-designed as {world_config.runner_name} with unique 3D model geometry")

    def _delete_meshes(self) -> None:
        for attr in ("mesh_torso", "mesh_head", "mesh_arm_left", "mesh_arm_right",
                     "mesh_leg_left", "mesh_leg_right"):
            m = getattr(self, attr, None)
            if m is not None:
                m.delete()
                setattr(self, attr, None)

    def move_left(self) -> bool:
        return self.movement.move_left()

    def move_right(self) -> bool:
        return self.movement.move_right()

    def jump(self) -> bool:
        return self.movement.jump()

    def slide(self) -> bool:
        return self.movement.slide()

    def update(self, delta_time: float) -> None:
        self.movement.update(delta_time)
        if getattr(self.movement, "just_landed", False):
            self.animation.trigger_landing()
            self.movement.just_landed = False
        self.animation.update(
            delta_time=delta_time,
            state=self.movement.state,
            lateral_velocity=self.movement.lateral_velocity,
            velocity_y=self.movement.velocity_y,
            is_grounded=self.movement.is_grounded
        )

    @property
    def position(self) -> np.ndarray:
        return self.movement.position

    def render(self, renderer: Renderer, shader: ShaderProgram, camera: Camera) -> None:
        px, py, pz = self.movement.x, self.movement.y, self.movement.z

        # 1. Torso
        torso_y = 0.80 + self.animation.torso_bob_y + self.animation.crouch_offset_y
        torso_t = pyrr.Matrix44.from_translation([px, py + torso_y, pz])
        torso_r_roll  = pyrr.Matrix44.from_z_rotation(np.radians(self.animation.torso_roll))
        torso_r_pitch = pyrr.Matrix44.from_x_rotation(np.radians(self.animation.torso_pitch))
        torso_matrix = torso_t * torso_r_roll * torso_r_pitch
        if self.mesh_torso:
            renderer.render(self.mesh_torso, shader, torso_matrix, camera)

        # 2. Head
        head_local_t = pyrr.Matrix44.from_translation([0.0, 0.65, 0.0])
        head_matrix = torso_matrix * head_local_t
        if self.mesh_head:
            renderer.render(self.mesh_head, shader, head_matrix, camera)

        # 3. Left Arm
        shoulder_l_t = pyrr.Matrix44.from_translation([-0.32, 0.58, 0.0])
        arm_l_r = pyrr.Matrix44.from_x_rotation(np.radians(self.animation.left_arm_pitch))
        arm_l_matrix = torso_matrix * shoulder_l_t * arm_l_r
        if self.mesh_arm_left:
            renderer.render(self.mesh_arm_left, shader, arm_l_matrix, camera)

        # 4. Right Arm
        shoulder_r_t = pyrr.Matrix44.from_translation([0.32, 0.58, 0.0])
        arm_r_r = pyrr.Matrix44.from_x_rotation(np.radians(self.animation.right_arm_pitch))
        arm_r_matrix = torso_matrix * shoulder_r_t * arm_r_r
        if self.mesh_arm_right:
            renderer.render(self.mesh_arm_right, shader, arm_r_matrix, camera)

        # 5. Left Leg
        hip_y = 0.80 + self.animation.crouch_offset_y
        hip_l_t = pyrr.Matrix44.from_translation([px - 0.16, py + hip_y, pz])
        leg_l_r = pyrr.Matrix44.from_x_rotation(np.radians(self.animation.left_leg_pitch))
        leg_l_matrix = hip_l_t * torso_r_roll * leg_l_r
        if self.mesh_leg_left:
            renderer.render(self.mesh_leg_left, shader, leg_l_matrix, camera)

        # 6. Right Leg
        hip_r_t = pyrr.Matrix44.from_translation([px + 0.16, py + hip_y, pz])
        leg_r_r = pyrr.Matrix44.from_x_rotation(np.radians(self.animation.right_leg_pitch))
        leg_r_matrix = hip_r_t * torso_r_roll * leg_r_r
        if self.mesh_leg_right:
            renderer.render(self.mesh_leg_right, shader, leg_r_matrix, camera)

    def delete(self) -> None:
        self._delete_meshes()
