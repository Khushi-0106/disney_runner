"""
villain.py - High-Fidelity 3D Disney Antagonist Entities.
Replaces blocky/Minecraft geometric primitives with smooth, organic,
distinct Disney villains:
 0. Lady Tremaine: Severe Victorian burgundy gown, grey pompadour updo, emerald brooch.
 1. Evil Queen: Royal purple robe, 5-point gold crown, black cowl, dramatic high white fan collar.
 2. Jafar: Towering black/gold sorcerer headdress with ruby feather, goatee, shoulder spires, cobra staff.
 3. Mother Gothel: Crimson velvet Renaissance dress, voluminous dark curls, hooded cloak.
 4. Scar: Predatory feline anatomy, sleek tawny pelt, shaggy black mane, scarred left eye.
 5. Ursula: Voluptuous sea witch silhouette, 6 writhing tentacles, sea-foam white hair, nautilus shell.
 6. Captain Hook: Scarlet naval frock coat with lace jabot, feathered cavalier hat, mustache, silver hook.
 7. Prince Hans: Southern Isles military uniform, gold epaulets, chest sash, riding boots, sideburns.
"""

from typing import Tuple, Sequence, Optional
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
# 1. VILLAIN LOWER BODY / SKIRT / TENTACLES / LEGS
# =============================================================================

def create_villain_skirt_mesh(world_idx: int, world_config) -> Mesh:
    vertices = []
    gw = list(world_config.villain_gown)
    ac = list(world_config.villain_accent)
    gold = [0.95, 0.82, 0.22]
    boots = [0.08, 0.08, 0.10]

    if world_idx == 0:
        # Lady Tremaine: Severe burgundy Victorian bell skirt with pleats
        add_flared_skirt(vertices, [0.0, 0.80, 0.0], [0.0, 0.0, 0.0], (0.24, 0.20), (0.46, 0.38), gw, sectors=16, pleats=8)
        # Black velvet front apron panel
        add_ellipsoid(vertices, [0.0, 0.40, -0.22], [0.14, 0.38, 0.05], [0.10, 0.08, 0.12], rings=6, sectors=8)

    elif world_idx == 1:
        # Evil Queen: Dramatic royal purple floor-length robe with gold rope cord belt
        add_flared_skirt(vertices, [0.0, 0.80, 0.0], [0.0, 0.0, 0.0], (0.25, 0.20), (0.48, 0.40), gw, sectors=16, pleats=6)
        # Gold hanging cord belt with tassel down front
        cord_pts = [[0.0, 0.78, -0.21], [0.02, 0.45, -0.25], [0.0, 0.10, -0.29]]
        add_curved_strand(vertices, cord_pts, radius=0.025, color=gold, sectors=6)
        add_sphere(vertices, [0.0, 0.10, -0.29], 0.05, gold, rings=4, sectors=6)

    elif world_idx == 2:
        # Jafar: Flowing pitch-black sorcerer robes with inner crimson silk panel
        black_robe = [0.08, 0.06, 0.08]
        red_trim = [0.85, 0.12, 0.15]
        add_flared_skirt(vertices, [0.0, 0.80, 0.0], [0.0, 0.0, 0.0], (0.24, 0.20), (0.45, 0.38), black_robe, sectors=16, pleats=6)
        # Crimson front slit
        add_ellipsoid(vertices, [0.0, 0.40, -0.22], [0.08, 0.38, 0.04], red_trim, rings=5, sectors=6)
        # Pointed black curled shoes
        add_ellipsoid(vertices, [-0.14, 0.04, -0.22], [0.065, 0.05, 0.14], boots, rings=5, sectors=6)
        add_ellipsoid(vertices, [ 0.14, 0.04, -0.22], [0.065, 0.05, 0.14], boots, rings=5, sectors=6)

    elif world_idx == 4:
        # Scar: Sleek black-maned lion predator body, muscular hind legs, and tufted tail
        lion_fur = [0.55, 0.42, 0.24]
        black_fur = [0.10, 0.08, 0.10]
        # Predatory hind quarters
        add_ellipsoid(vertices, [0.0, 0.38, 0.0], [0.26, 0.28, 0.26], lion_fur, rings=8, sectors=12)
        # Hind legs
        add_tapered_cylinder(vertices, [-0.16, 0.0, -0.05], [-0.16, 0.38, 0.0], 0.08, 0.10, lion_fur, sectors=8)
        add_tapered_cylinder(vertices, [ 0.16, 0.0, -0.05], [ 0.16, 0.38, 0.0], 0.08, 0.10, lion_fur, sectors=8)
        # Tail with black tuft
        tail_pts = [[0.0, 0.25, 0.20], [0.0, 0.40, 0.40], [0.0, 0.55, 0.48], [0.0, 0.65, 0.42]]
        add_curved_strand(vertices, tail_pts, radius=0.038, color=lion_fur, sectors=6)
        add_sphere(vertices, [0.0, 0.65, 0.42], 0.08, black_fur, rings=5, sectors=6)

    elif world_idx == 5:
        # Ursula: Monumental octopoid silhouette with 6 thick writhing tentacles with purple suckers
        tentacle_black = [0.12, 0.08, 0.14]
        tentacle_purple = [0.65, 0.20, 0.70]
        # Curvy voluptuous dress base
        add_flared_skirt(vertices, [0.0, 0.80, 0.0], [0.0, 0.0, 0.0], (0.34, 0.28), (0.55, 0.48), tentacle_black, sectors=16, pleats=4)
        # 6 Curled animated octopus tentacles sprawling outwards
        tentacle_configs = [
            [[-0.35, 0.30, -0.15], [-0.60, 0.18, -0.30], [-0.75, 0.05, -0.15], [-0.68, 0.15, 0.05]],
            [[ 0.35, 0.30, -0.15], [ 0.60, 0.18, -0.30], [ 0.75, 0.05, -0.15], [ 0.68, 0.15, 0.05]],
            [[-0.40, 0.25,  0.15], [-0.65, 0.15,  0.35], [-0.55, 0.05,  0.55], [-0.40, 0.15, 0.50]],
            [[ 0.40, 0.25,  0.15], [ 0.65, 0.15,  0.35], [ 0.55, 0.05,  0.55], [ 0.40, 0.15, 0.50]],
            [[ 0.0,  0.22, -0.32], [ 0.0,  0.10, -0.55], [ 0.15, 0.15, -0.65], [ 0.25, 0.25, -0.55]],
            [[ 0.0,  0.22,  0.32], [ 0.0,  0.10,  0.55], [-0.15, 0.15,  0.65], [-0.25, 0.25,  0.55]]
        ]
        for t_pts in tentacle_configs:
            add_curved_strand(vertices, t_pts, radius=0.08, color=tentacle_purple, sectors=8)

    elif world_idx == 6:
        # Captain Hook: Crimson naval breeches with white stockings and buckle shoes
        crimson = [0.72, 0.10, 0.15]
        white = [0.96, 0.96, 0.98]
        # Puffed breeches
        add_ellipsoid(vertices, [-0.16, 0.55, 0.0], [0.12, 0.16, 0.12], crimson, rings=6, sectors=8)
        add_ellipsoid(vertices, [ 0.16, 0.55, 0.0], [0.12, 0.16, 0.12], crimson, rings=6, sectors=8)
        # White stockings
        add_tapered_cylinder(vertices, [-0.16, 0.08, 0.0], [-0.16, 0.45, 0.0], 0.065, 0.08, white, sectors=8)
        add_tapered_cylinder(vertices, [ 0.16, 0.08, 0.0], [ 0.16, 0.45, 0.0], 0.065, 0.08, white, sectors=8)
        # Black buckle shoes
        add_ellipsoid(vertices, [-0.16, 0.04, -0.06], [0.07, 0.05, 0.13], boots, rings=5, sectors=6)
        add_ellipsoid(vertices, [ 0.16, 0.04, -0.06], [0.07, 0.05, 0.13], boots, rings=5, sectors=6)
        add_sphere(vertices, [-0.16, 0.07, -0.10], 0.025, gold, rings=4, sectors=6)
        add_sphere(vertices, [ 0.16, 0.07, -0.10], 0.025, gold, rings=4, sectors=6)

    elif world_idx == 7:
        # Prince Hans: Tailored navy military trousers and polished black tall riding boots
        navy = [0.14, 0.18, 0.32]
        add_tapered_cylinder(vertices, [-0.16, 0.40, 0.0], [-0.16, 0.80, 0.0], 0.08, 0.095, navy, sectors=8)
        add_tapered_cylinder(vertices, [ 0.16, 0.40, 0.0], [ 0.16, 0.80, 0.0], 0.08, 0.095, navy, sectors=8)
        # Black riding boots with cuffs
        add_tapered_cylinder(vertices, [-0.16, 0.0, 0.0], [-0.16, 0.42, 0.0], 0.07, 0.085, boots, sectors=8)
        add_tapered_cylinder(vertices, [ 0.16, 0.0, 0.0], [ 0.16, 0.42, 0.0], 0.07, 0.085, boots, sectors=8)
        add_ellipsoid(vertices, [-0.16, 0.04, -0.06], [0.07, 0.05, 0.13], boots, rings=5, sectors=6)
        add_ellipsoid(vertices, [ 0.16, 0.04, -0.06], [0.07, 0.05, 0.13], boots, rings=5, sectors=6)

    else:
        # Mother Gothel: Deep crimson velvet Renaissance dress with gold hem
        add_flared_skirt(vertices, [0.0, 0.80, 0.0], [0.0, 0.0, 0.0], (0.24, 0.20), (0.46, 0.38), gw, sectors=16, pleats=6)
        # Gold hem ribbon
        add_flared_skirt(vertices, [0.0, 0.08, 0.0], [0.0, 0.0, 0.0], (0.44, 0.36), (0.47, 0.39), gold, sectors=16, pleats=6)

    return _mesh(vertices)


# =============================================================================
# 2. VILLAIN TORSO & SHOULDER CAPE MESH FACTORY
# =============================================================================

def create_villain_torso_mesh(world_idx: int, world_config) -> Mesh:
    vertices = []
    gw = list(world_config.villain_gown)
    ac = list(world_config.villain_accent)
    sk = list(world_config.villain_skin)
    gold = [0.95, 0.82, 0.22]
    white = [0.96, 0.96, 0.98]

    if world_idx == 0:
        # Lady Tremaine: Severe Victorian burgundy bodice with pleated shoulder gigot puffs & emerald brooch
        add_tapered_cylinder(vertices, [0.0, 0.0, 0.0], [0.0, 0.65, 0.0], 0.22, 0.26, gw, sectors=12)
        # Gigot shoulder puffs
        add_sphere(vertices, [-0.30, 0.55, 0.0], 0.13, gw, rings=6, sectors=8)
        add_sphere(vertices, [ 0.30, 0.55, 0.0], 0.13, gw, rings=6, sectors=8)
        # Emerald brooch at neck
        add_sphere(vertices, [0.0, 0.58, -0.16], 0.04, [0.10, 0.85, 0.45], rings=5, sectors=6)

    elif world_idx == 1:
        # Evil Queen: Dramatic royal purple robe with tall white fan collar behind neck
        add_tapered_cylinder(vertices, [0.0, 0.0, 0.0], [0.0, 0.65, 0.0], 0.22, 0.26, gw, sectors=12)
        # Dramatic white fan collar behind head (+Z)
        collar_pts = [[-0.28, 0.50, 0.08], [0.0, 0.95, 0.18], [0.28, 0.50, 0.08]]
        add_curved_strand(vertices, collar_pts, radius=0.065, color=white, sectors=8)
        # Ruby brooch at chest
        add_sphere(vertices, [0.0, 0.52, -0.16], 0.045, [0.85, 0.12, 0.15], rings=5, sectors=6)

    elif world_idx == 2:
        # Jafar: Dramatic pointed black/red shoulder spires & cobra chest emblem
        black_robe = [0.08, 0.06, 0.08]
        red_spire = [0.85, 0.12, 0.15]
        add_tapered_cylinder(vertices, [0.0, 0.0, 0.0], [0.0, 0.65, 0.0], 0.22, 0.26, black_robe, sectors=12)
        # Wide sweeping shoulder spires
        add_tapered_cylinder(vertices, [-0.20, 0.50, 0.0], [-0.42, 0.72, 0.0], 0.12, 0.03, red_spire, sectors=8)
        add_tapered_cylinder(vertices, [ 0.20, 0.50, 0.0], [ 0.42, 0.72, 0.0], 0.12, 0.03, red_spire, sectors=8)
        # Golden cobra chest emblem
        add_sphere(vertices, [0.0, 0.46, -0.16], 0.045, gold, rings=5, sectors=6)

    elif world_idx == 4:
        # Scar: Voluminous sinister black shaggy lion mane completely draping upper chest & shoulders
        lion_fur = [0.55, 0.42, 0.24]
        black_mane = [0.10, 0.08, 0.10]
        add_ellipsoid(vertices, [0.0, 0.35, 0.0], [0.24, 0.28, 0.26], lion_fur, rings=8, sectors=12)
        # Shaggy black predatory mane
        add_ellipsoid(vertices, [0.0, 0.55, 0.0], [0.32, 0.24, 0.30], black_mane, rings=8, sectors=12)

    elif world_idx == 5:
        # Ursula: Voluptuous strapless black corset with glowing gold nautilus shell necklace
        black_corset = [0.10, 0.08, 0.12]
        add_tapered_cylinder(vertices, [0.0, 0.0, 0.0], [0.0, 0.65, 0.0], 0.28, 0.32, black_corset, sectors=12)
        # Decolletage skin
        add_ellipsoid(vertices, [0.0, 0.55, -0.15], [0.18, 0.12, 0.08], sk, rings=6, sectors=8)
        # Glowing nautilus shell pendant
        add_sphere(vertices, [0.0, 0.44, -0.18], 0.05, gold, rings=5, sectors=6)

    elif world_idx == 6:
        # Captain Hook: Scarlet naval officer coat with gold frogging & white lace jabot
        crimson = [0.72, 0.10, 0.15]
        add_tapered_cylinder(vertices, [0.0, 0.0, 0.0], [0.0, 0.65, 0.0], 0.24, 0.28, crimson, sectors=12)
        # Ruffled lace cravat / jabot at throat
        add_ellipsoid(vertices, [0.0, 0.55, -0.17], [0.10, 0.12, 0.06], white, rings=6, sectors=8)
        # Gold braided frog closures
        for yb in [0.24, 0.36, 0.48]:
            add_tapered_cylinder(vertices, [-0.14, yb, -0.17], [0.14, yb, -0.17], 0.02, 0.02, gold, sectors=6)

    elif world_idx == 7:
        # Prince Hans: White military dress uniform with red chest sash & gold epaulets
        tunic_white = [0.92, 0.94, 0.98]
        crimson_sash = [0.85, 0.12, 0.15]
        add_tapered_cylinder(vertices, [0.0, 0.0, 0.0], [0.0, 0.65, 0.0], 0.22, 0.26, tunic_white, sectors=12)
        # Diagonal crimson chest sash
        sash_pts = [[-0.24, 0.60, -0.12], [0.0, 0.36, -0.17], [0.22, 0.12, -0.14]]
        add_curved_strand(vertices, sash_pts, radius=0.035, color=crimson_sash, sectors=6)
        # Gold fringed epaulets on shoulders
        add_sphere(vertices, [-0.30, 0.60, 0.0], 0.09, gold, rings=5, sectors=7)
        add_sphere(vertices, [ 0.30, 0.60, 0.0], 0.09, gold, rings=5, sectors=7)

    else:
        # Mother Gothel: Crimson velvet Renaissance dress with gold trim
        add_tapered_cylinder(vertices, [0.0, 0.0, 0.0], [0.0, 0.65, 0.0], 0.22, 0.25, gw, sectors=12)
        add_tapered_cylinder(vertices, [0.0, 0.08, 0.0], [0.0, 0.14, 0.0], 0.24, 0.23, gold, sectors=10)

    return _mesh(vertices)


# =============================================================================
# 3. VILLAIN HEAD, HAIR, CROWN & SINISTER FACIAL FEATURES
# =============================================================================

def create_villain_head_mesh(world_idx: int, world_config) -> Mesh:
    vertices = []
    sk = list(world_config.villain_skin)
    hr = list(world_config.villain_hair)
    gold = [0.95, 0.82, 0.22]
    white = [0.96, 0.96, 0.98]

    # Base head
    head_c = [0.0, 0.16, 0.0]
    head_r = [0.16, 0.18, 0.16]
    add_ellipsoid(vertices, head_c, head_r, sk, rings=10, sectors=14)

    # Sinister Expressive Disney Villain Face on front (-Z)
    gender = "male" if world_idx in (2, 4, 6, 7) else "female"
    eye_col = (0.2, 0.8, 0.3) if world_idx in (0, 1) else ((0.85, 0.65, 0.15) if world_idx in (2, 4) else (0.15, 0.45, 0.85))
    lip_col = (0.6, 0.12, 0.15) if gender == "female" else (0.7, 0.35, 0.3)
    add_disney_face(vertices, head_c, head_r, eye_color=eye_col, lip_color=lip_col, gender=gender, facing_z=-1.0)

    if world_idx == 0:
        # Lady Tremaine: Severe silver-grey Victorian pompadour updo
        add_ellipsoid(vertices, [0.0, 0.25, 0.04], [0.19, 0.18, 0.19], hr, rings=8, sectors=12)
        # Towering sculpted pompadour bun
        add_ellipsoid(vertices, [0.0, 0.44, 0.02], [0.15, 0.16, 0.14], hr, rings=7, sectors=10)

    elif world_idx == 1:
        # Evil Queen: Black cowl balaclava hood & tall 5-point golden queen crown
        add_ellipsoid(vertices, [0.0, 0.20, 0.04], [0.18, 0.18, 0.18], [0.10, 0.08, 0.12], rings=8, sectors=12)
        # Tall 5-spiked golden crown
        add_tapered_cylinder(vertices, [0.0, 0.30, 0.0], [0.0, 0.42, 0.0], 0.18, 0.22, gold, sectors=10)
        for sx in [-0.16, -0.08, 0.0, 0.08, 0.16]:
            add_tapered_cylinder(vertices, [sx, 0.40, -0.16], [sx * 1.1, 0.58, -0.16], 0.025, 0.005, gold, sectors=5)
            add_sphere(vertices, [sx * 1.1, 0.58, -0.16], 0.015, white, rings=3, sectors=4)

    elif world_idx == 2:
        # Jafar: Towering black/yellow striped sorcerer headdress with cabochon ruby feather & goatee
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.18, 0.18, 0.18], [0.08, 0.06, 0.08], rings=8, sectors=12)
        # Towering mitre headdress
        add_tapered_cylinder(vertices, [0.0, 0.28, 0.0], [0.0, 0.62, 0.0], 0.19, 0.14, [0.08, 0.06, 0.08], sectors=10)
        # Large oval ruby feather clasp
        add_sphere(vertices, [0.0, 0.42, -0.17], 0.05, [0.85, 0.12, 0.15], rings=5, sectors=6)
        # Sinister twisted black goatee beard
        goatee_pts = [[0.0, 0.02, -0.16], [0.0, -0.10, -0.19], [0.0, -0.20, -0.17]]
        add_curved_strand(vertices, goatee_pts, radius=0.025, color=[0.08, 0.06, 0.08], sectors=4)

    elif world_idx == 4:
        # Scar: Predatory lion head with dark mane, scarred eye, white fangs
        lion_fur = [0.55, 0.42, 0.24]
        black_mane = [0.10, 0.08, 0.10]
        add_sphere(vertices, [0.0, 0.18, 0.0], 0.19, lion_fur, rings=8, sectors=12)
        # Whiskered snout & fangs
        add_ellipsoid(vertices, [0.0, 0.12, -0.16], [0.10, 0.09, 0.11], [0.65, 0.52, 0.35], rings=6, sectors=8)
        # Protruding white fangs
        add_tapered_cylinder(vertices, [-0.05, 0.08, -0.22], [-0.05, 0.02, -0.22], 0.015, 0.005, white, sectors=4)
        add_tapered_cylinder(vertices, [ 0.05, 0.08, -0.22], [ 0.05, 0.02, -0.22], 0.015, 0.005, white, sectors=4)
        # Shaggy black mane framing head
        add_ellipsoid(vertices, [0.0, 0.26, 0.08], [0.26, 0.18, 0.20], black_mane, rings=7, sectors=10)

    elif world_idx == 5:
        # Ursula: Shock of sweeping sea-foam white-lavender hair swept upward
        hair_white = [0.92, 0.90, 0.98]
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.20, 0.18, 0.20], hair_white, rings=8, sectors=12)
        # Voluminous upward wave locks
        wave_pts = [[0.0, 0.30, 0.0], [0.0, 0.48, -0.06], [0.0, 0.65, 0.04]]
        add_curved_strand(vertices, wave_pts, radius=0.08, color=hair_white, sectors=6)

    elif world_idx == 6:
        # Captain Hook: Grand scarlet cavalier hat with sweeping white ostrich plume & curled mustache
        cavalier_red = [0.72, 0.10, 0.15]
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.18, 0.16, 0.18], hr, rings=8, sectors=12)
        # Wide-brimmed cavalier hat
        add_flared_skirt(vertices, [0.0, 0.28, 0.0], [0.0, 0.28, 0.0], (0.20, 0.20), (0.38, 0.34), cavalier_red, sectors=12)
        add_ellipsoid(vertices, [0.0, 0.36, 0.0], [0.18, 0.12, 0.16], cavalier_red, rings=6, sectors=8)
        # Sweeping white ostrich feather plume
        plume_pts = [[-0.18, 0.32, -0.06], [-0.26, 0.50, 0.04], [-0.15, 0.65, 0.14]]
        add_curved_strand(vertices, plume_pts, radius=0.045, color=white, sectors=6)
        # Waxed curled black mustache
        mustache_l = [[0.0, 0.06, -0.17], [-0.08, 0.08, -0.16], [-0.14, 0.12, -0.13]]
        mustache_r = [[0.0, 0.06, -0.17], [ 0.08, 0.08, -0.16], [ 0.14, 0.12, -0.13]]
        add_curved_strand(vertices, mustache_l, radius=0.015, color=hr, sectors=4)
        add_curved_strand(vertices, mustache_r, radius=0.015, color=hr, sectors=4)

    elif world_idx == 7:
        # Prince Hans: Sleek auburn swept hair with distinct sideburns
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.18, 0.16, 0.18], hr, rings=8, sectors=12)
        # Sideburns
        add_ellipsoid(vertices, [-0.16, 0.10, -0.04], [0.03, 0.08, 0.04], hr, rings=4, sectors=5)
        add_ellipsoid(vertices, [ 0.16, 0.10, -0.04], [0.03, 0.08, 0.04], hr, rings=4, sectors=5)

    else:
        # Mother Gothel: Cascading voluminous black curls
        add_ellipsoid(vertices, [0.0, 0.22, 0.04], [0.20, 0.18, 0.20], hr, rings=8, sectors=12)
        curl_l = [[-0.18, 0.20, 0.0], [-0.24, 0.02, 0.06], [-0.20, -0.18, 0.10]]
        curl_r = [[ 0.18, 0.20, 0.0], [ 0.24, 0.02, 0.06], [ 0.20, -0.18, 0.10]]
        add_curved_strand(vertices, curl_l, radius=0.05, color=hr, sectors=6)
        add_curved_strand(vertices, curl_r, radius=0.05, color=hr, sectors=6)

    return _mesh(vertices)


# =============================================================================
# 4. VILLAIN ARMS MESH FACTORY (PREDATORY REACHING LIMBS & ACCESSORIES)
# =============================================================================

def create_villain_arm_l_mesh(world_idx: int, world_config) -> Mesh:
    """Left Arm. For Captain Hook (world 6), this holds the iconic gleaming silver hook!"""
    vertices = []
    gw = list(world_config.villain_gown)
    sk = list(world_config.villain_skin)
    silver = [0.88, 0.92, 0.96]

    add_sphere(vertices, [0.0, 0.0, 0.0], 0.095, gw, rings=5, sectors=8)
    add_tapered_cylinder(vertices, [0.0, -0.30, 0.0], [0.0, 0.0, 0.0], 0.07, 0.085, gw, sectors=8)
    add_sphere(vertices, [0.0, -0.30, 0.0], 0.07, gw, rings=5, sectors=6)

    if world_idx == 6:  # Captain Hook: Gleaming curved silver hook on left arm!
        add_tapered_cylinder(vertices, [0.0, -0.46, 0.0], [0.0, -0.30, 0.0], 0.065, 0.07, gw, sectors=8)
        # Silver socket cuff
        add_tapered_cylinder(vertices, [0.0, -0.52, 0.0], [0.0, -0.46, 0.0], 0.06, 0.065, silver, sectors=8)
        # Curved gleaming silver hook
        hook_pts = [[0.0, -0.52, 0.0], [0.0, -0.64, 0.0], [0.0, -0.72, -0.08], [0.0, -0.66, -0.14], [0.0, -0.58, -0.10]]
        add_curved_strand(vertices, hook_pts, radius=0.022, color=silver, sectors=6)
    else:
        add_tapered_cylinder(vertices, [0.0, -0.50, 0.0], [0.0, -0.30, 0.0], 0.06, 0.07, gw, sectors=8)
        # Predatory grasping hand
        add_ellipsoid(vertices, [0.0, -0.56, -0.02], [0.05, 0.07, 0.04], sk, rings=5, sectors=6)

    return _mesh(vertices)


def create_villain_arm_r_mesh(world_idx: int, world_config) -> Mesh:
    """Right Arm. For Jafar (world 2), this holds the golden cobra staff!"""
    vertices = []
    gw = list(world_config.villain_gown)
    sk = list(world_config.villain_skin)
    gold = [0.95, 0.82, 0.22]

    add_sphere(vertices, [0.0, 0.0, 0.0], 0.095, gw, rings=5, sectors=8)
    add_tapered_cylinder(vertices, [0.0, -0.30, 0.0], [0.0, 0.0, 0.0], 0.07, 0.085, gw, sectors=8)
    add_sphere(vertices, [0.0, -0.30, 0.0], 0.07, gw, rings=5, sectors=6)
    add_tapered_cylinder(vertices, [0.0, -0.50, 0.0], [0.0, -0.30, 0.0], 0.06, 0.07, gw, sectors=8)
    add_ellipsoid(vertices, [0.0, -0.56, -0.02], [0.05, 0.07, 0.04], sk, rings=5, sectors=6)

    if world_idx == 2:  # Jafar: Golden cobra staff in right hand
        add_tapered_cylinder(vertices, [0.04, -0.85, -0.05], [0.04, 0.35, -0.05], 0.025, 0.025, gold, sectors=6)
        # Coiled cobra head at top of staff
        add_sphere(vertices, [0.04, 0.38, -0.05], 0.065, gold, rings=5, sectors=6)
        # Red ruby eyes on cobra
        add_sphere(vertices, [0.02, 0.40, -0.09], 0.012, [0.9, 0.1, 0.1], rings=3, sectors=4)
        add_sphere(vertices, [0.06, 0.40, -0.09], 0.012, [0.9, 0.1, 0.1], rings=3, sectors=4)

    return _mesh(vertices)


# =============================================================================
# 5. VILLAIN ANIMATION CONTROLLER
# =============================================================================

class VillainAnimation:
    """Calculates predatory reach, lunging stride, and cinematic catch animations."""

    def __init__(self):
        self.phase: float = 0.0
        self.run_speed: float = 8.5
        self.cadence: float = settings.PLAYER_RUN_CADENCE
        self.arm_l_pitch: float = 0.0
        self.arm_r_pitch: float = 0.0
        self.torso_bob_y: float = 0.0
        self.torso_pitch: float = 8.0
        self.is_caught: bool = False
        self.catch_phase: float = 0.0

    def trigger_caught(self) -> None:
        self.is_caught = True
        self.catch_phase = 0.0

    def update(
        self,
        delta_time: float,
        proximity_state: str = "safe",
        distance: float = 12.0,
        proximity_ratio: float = None
    ) -> None:
        if delta_time <= 0.0:
            return

        if proximity_ratio is not None:
            distance = 12.0 - max(0.0, min(1.0, proximity_ratio)) * 10.0

        self.phase += self.run_speed * delta_time

        if self.is_caught:
            # Cinematic lunging capture animation
            self.catch_phase = min(1.0, self.catch_phase + 4.0 * delta_time)
            lunge = self.catch_phase
            # Lunge forward with both arms grasping forward at -85 degrees
            self.torso_pitch = 8.0 + lunge * 28.0
            self.torso_bob_y = -lunge * 0.18
            self.arm_l_pitch = -lunge * 85.0
            self.arm_r_pitch = -lunge * 85.0
            return

        # Distance-based predatory reaching: the closer the villain, the more aggressively they reach!
        reach_intensity = max(0.0, min(1.0, (10.0 - distance) / 8.0))
        forward_reach = -reach_intensity * 55.0

        stride = np.sin(self.phase)
        self.torso_bob_y = abs(np.cos(self.phase)) * 0.06
        self.torso_pitch = 8.0 + reach_intensity * 12.0

        # Alternate arm swing offset by predatory forward reach
        self.arm_l_pitch = (stride * 28.0) + forward_reach
        self.arm_r_pitch = (-stride * 28.0) + forward_reach


# =============================================================================
# 6. COMPLETE VILLAIN ENTITY INTEGRATION
# =============================================================================

class Villain:
    """3D Pursuing Disney Antagonist Entity with organic geometry and dynamic reach."""

    def __init__(self):
        self.animation = VillainAnimation()
        self.x: float = 0.0
        self.y: float = 0.0
        self.z: float = settings.VILLAIN_START_DISTANCE
        self.target_x: float = 0.0
        self.world_index: int = 0

        from worlds.world_config import get_world
        self._build_for_world(0, get_world(0))

    def _build_for_world(self, world_idx: int, world_config) -> None:
        self.world_index = world_idx
        self.mesh_skirt = create_villain_skirt_mesh(world_idx, world_config)
        self.mesh_torso = create_villain_torso_mesh(world_idx, world_config)
        self.mesh_head  = create_villain_head_mesh(world_idx, world_config)
        self.mesh_arm_l = create_villain_arm_l_mesh(world_idx, world_config)
        self.mesh_arm_r = create_villain_arm_r_mesh(world_idx, world_config)

    def apply_world_config(self, world_config) -> None:
        self._delete_meshes()
        self._build_for_world(world_config.index, world_config)
        print(f"[VILLAIN] Re-designed as {world_config.villain_name} with unique 3D antagonist geometry")

    def _delete_meshes(self) -> None:
        for attr in ("mesh_skirt", "mesh_torso", "mesh_head", "mesh_arm_l", "mesh_arm_r"):
            m = getattr(self, attr, None)
            if m is not None:
                m.delete()
                setattr(self, attr, None)

    def reset(self) -> None:
        self.x = 0.0
        self.y = 0.0
        self.z = settings.VILLAIN_START_DISTANCE
        self.target_x = 0.0
        self.animation.is_caught = False
        self.animation.catch_phase = 0.0

    def update(
        self,
        delta_time: float,
        player_x: float = 0.0,
        chase_distance: float = 12.0,
        proximity_state: str = "safe",
        player_z: float = 0.0,
        proximity_ratio: float = None
    ) -> None:
        if delta_time <= 0.0:
            return

        # Follow player lane with smooth damping and lateral visibility offset
        lat_offset = getattr(settings, "VILLAIN_LATERAL_OFFSET", 0.75)
        # Offset to side based on player lane to stay clearly framed by the camera
        side_sign = 1.0 if player_x <= 0.0 else -1.0
        self.target_x = player_x + (side_sign * lat_offset)

        track_speed = getattr(settings, "VILLAIN_LATERAL_FOLLOW_SPEED", 6.5)
        diff_x = self.target_x - self.x
        decay = 1.0 - np.exp(-track_speed * delta_time)
        self.x += diff_x * decay

        # Match pursuit distance behind player (Z is positive behind player running to -Z)
        self.z = player_z + chase_distance

        self.animation.update(
            delta_time=delta_time,
            proximity_state=proximity_state,
            distance=chase_distance,
            proximity_ratio=proximity_ratio
        )

    def render(self, renderer: Renderer, shader: ShaderProgram, camera: Camera) -> None:
        vx, vy, vz = self.x, self.y, self.z
        scale_val = 1.25
        scale_mat = pyrr.Matrix44.from_scale([scale_val, scale_val, scale_val])

        # 1. Lower Body / Skirt
        skirt_matrix = pyrr.Matrix44.from_translation([vx, vy, vz]) * scale_mat
        if self.mesh_skirt:
            renderer.render(self.mesh_skirt, shader, skirt_matrix, camera)

        # 2. Torso
        torso_y = (0.80 + self.animation.torso_bob_y) * scale_val
        torso_t = pyrr.Matrix44.from_translation([vx, vy + torso_y, vz])
        torso_pitch = pyrr.Matrix44.from_x_rotation(np.radians(self.animation.torso_pitch))
        torso_matrix = torso_t * torso_pitch * scale_mat
        if self.mesh_torso:
            renderer.render(self.mesh_torso, shader, torso_matrix, camera)

        # 3. Head
        head_t = pyrr.Matrix44.from_translation([0.0, 0.70, 0.0])
        head_matrix = torso_matrix * head_t
        if self.mesh_head:
            renderer.render(self.mesh_head, shader, head_matrix, camera)

        # 4. Left Arm (or Hook for Captain Hook)
        shoulder_l_t = pyrr.Matrix44.from_translation([-0.36, 0.60, 0.0])
        arm_l_r = pyrr.Matrix44.from_x_rotation(np.radians(self.animation.arm_l_pitch))
        arm_l_matrix = torso_matrix * shoulder_l_t * arm_l_r
        if self.mesh_arm_l:
            renderer.render(self.mesh_arm_l, shader, arm_l_matrix, camera)

        # 5. Right Arm (or Cobra Staff for Jafar)
        shoulder_r_t = pyrr.Matrix44.from_translation([0.36, 0.60, 0.0])
        arm_r_r = pyrr.Matrix44.from_x_rotation(np.radians(self.animation.arm_r_pitch))
        arm_r_matrix = torso_matrix * shoulder_r_t * arm_r_r
        if self.mesh_arm_r:
            renderer.render(self.mesh_arm_r, shader, arm_r_matrix, camera)

    def delete(self) -> None:
        self._delete_meshes()
