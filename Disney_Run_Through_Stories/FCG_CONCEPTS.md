# FUNDAMENTALS OF COMPUTER GRAPHICS (FCG)
## TECHNICAL DEMONSTRATION & CONCEPTUAL SPECIFICATION
### PROJECT: DISNEY – RUN THROUGH THE STORIES
**Target Environment:** Native C++, Modern OpenGL 3.3 Core Profile, GLSL 330, Code::Blocks IDE, MinGW-w64

---

## 1. EXECUTIVE SUMMARY & ARCHITECTURAL OVERVIEW

*Disney: Run Through the Stories* is a high-performance 3D endless runner built natively in C++ and Modern OpenGL 3.3 Core Profile. Designed specifically for academic rigor in **Fundamentals of Computer Graphics (FCG)**, this project directly implements, visualizes, and demonstrates foundational computer graphics principles through an interactive Disney-themed simulation.

Rather than relying on high-level commercial game engines (e.g., Unity, Unreal) or scripting abstraction layers, every stage of the graphics and simulation pipeline is written explicitly using low-level API constructs:
- **Graphics API:** OpenGL 3.3 Core Profile (Forward-compatible).
- **Shader Pipeline:** Custom GLSL 330 core Vertex and Fragment shaders.
- **Mathematics Engine:** Linear algebra and matrix transformations based on GLM architecture (`vec2`, `vec3`, `vec4`, `mat4`, `mat3`).
- **Memory & Geometry:** Direct Vertex Array Objects (VAO), Vertex Buffer Objects (VBO), and Element Buffer Objects (EBO) managing interleaved vertex attributes.
- **Illumination Model:** Multi-light Blinn-Phong specular reflection, Lambertian diffuse, hemispheric ambient, Fresnel rim lighting, and depth-based atmospheric distance fog.
- **Audio System:** Lightweight low-latency native sound synthesis and playback via `miniaudio` and Windows multimedia audio buffers.
- **Development Toolchain:** Configured for the Code::Blocks IDE (`.cbp` project) and MinGW-w64 compiler toolchain on Windows.

---

## 2. MODERN OPENGL 3.3 CORE PROFILE GRAPHICS PIPELINE

```
+-----------------------------------------------------------------------------------+
|                           PROGRAMMABLE GRAPHICS PIPELINE                          |
+-----------------------------------------------------------------------------------+
  [Vertex Data: Pos, Norm, UV, Color] 
                  |
                  v
       +--------------------+
       |   VERTEX SHADER    | <--- Uniforms: Model, View, Projection, Normal Matrix
       +--------------------+
                  |
                  v
       +--------------------+
       | PRIMITIVE ASSEMBLY | <--- GL_TRIANGLES (Index buffer via EBO)
       +--------------------+
                  |
                  v
       +--------------------+
       |   RASTERIZATION    | <--- Perspective Division (NDC), Viewport Transform
       +--------------------+
                  |
                  v
       +--------------------+
       |  FRAGMENT SHADER   | <--- Blinn-Phong, Rim Glow, Fog, Texture Sampling
       +--------------------+
                  |
                  v
       +--------------------+
       | PER-SAMPLE TESTS   | <--- Depth Test (GL_LESS), Blending (GL_SRC_ALPHA)
       +--------------------+
                  |
                  v
             FRAMEBUFFER (Display on Screen)
```

The rendering engine strictly avoids legacy fixed-function pipeline calls (e.g., `glBegin`, `glEnd`, `glMatrixMode`, `glVertex3f`), operating entirely within the OpenGL 3.3 Core Profile architecture:

1. **Vertex Specification:** Vertices are packaged into an interleaved memory layout (`struct Vertex`) holding 3D spatial position, vertex normal vector, UV texture coordinate, and RGBA vertex color:
   $$\text{Stride} = \text{sizeof}(\text{Vertex}) = 3\times 4 + 3\times 4 + 2\times 4 + 4\times 4 = 48\text{ bytes}$$
2. **Vertex Shader Execution (`assets/shaders/standard.vert`):** Transforms object-space coordinates to homogeneous clip coordinates via Model-View-Projection (MVP) matrix multiplication. It also computes world-space fragment coordinates and transforms normal vectors using the normal matrix.
3. **Primitive Assembly & Clipping:** Triangles are assembled from index streams stored in Element Buffer Objects (`GL_ELEMENT_ARRAY_BUFFER`), and geometry outside the view frustum $[-w, w]^3$ is clipped.
4. **Rasterization & Interpolation:** Perspective division converts homogeneous clip coordinates to Normalized Device Coordinates (NDC) in $[-1, 1]^3$, followed by screen mapping to viewport pixels. Vertex attributes are interpolated across triangle fragments with perspective-correct barycentric weights.
5. **Fragment Shader Execution (`assets/shaders/standard.frag`):** Evaluates illumination equations (Blinn-Phong, ambient, diffuse, specular, rim glow, atmospheric fog) per fragment.
6. **Per-Sample Operations:** Evaluates Depth Testing (`GL_DEPTH_TEST`) against the 24-bit Z-buffer and Alpha Blending (`GL_BLEND`) for transparent spell shields, translucent capes, and 2D UI elements.

---

## 3. 3D GEOMETRIC TRANSFORMATIONS & MATRIX MATHEMATICS

### 3.1 Model Matrix Formulation ($M$)
To place any 3D asset (player, obstacle, castle tower, villain) into world space, a composite Model Matrix $M \in \mathbb{R}^{4 \times 4}$ is constructed:

$$M = T(\mathbf{t}) \cdot R_y(\theta_y) \cdot R_x(\theta_x) \cdot R_z(\theta_z) \cdot S(\mathbf{s})$$

Where:
- **Translation Matrix $T(\mathbf{t})$:**
  $$T(\mathbf{t}) = \begin{bmatrix} 1 & 0 & 0 & t_x \\ 0 & 1 & 0 & t_y \\ 0 & 0 & 1 & t_z \\ 0 & 0 & 0 & 1 \end{bmatrix}$$
- **Rotation Matrices $R(\theta)$:** Evaluated via Rodrigues' rotation formula around arbitrary axes, or decomposed into principal Euler axes (e.g., yaw for player running direction, pitch for slide tilt, roll for lateral lane dodges).
- **Scale Matrix $S(\mathbf{s})$:**
  $$S(\mathbf{s}) = \begin{bmatrix} s_x & 0 & 0 & 0 \\ 0 & s_y & 0 & 0 \\ 0 & 0 & s_z & 0 \\ 0 & 0 & 0 & 1 \end{bmatrix}$$

### 3.2 Normal Matrix Transformation
When non-uniform scaling is applied (such as squash-and-stretch during jump anticipation or character landing), multiplying surface normals by the standard Model Matrix distorts perpendicularity. The engine computes and applies the mathematically correct Normal Matrix $N$:

$$N = (M^{-1})^T$$

In GLSL (`standard.vert`), this guarantees that normal vectors remain orthogonal to the transformed surface:
```glsl
mat3 normalMatrix = mat3(u_Model); // For rigid body and uniform scaling
Normal = normalize(normalMatrix * aNormal);
```

---

## 4. CAMERA & VIEWING TRANSFORMATIONS

### 4.1 Third-Person Tracking with Exponential Damping
The camera maintains a dynamic offset vector $\mathbf{o} = [0, 4.2, 7.5]^T$ behind the running Disney protagonist. To achieve cinematic fluidity rather than robotic stiffness, the camera position $\mathbf{C}(t)$ interpolates toward the desired target $\mathbf{C}_{\text{des}}(t)$ via exponential smoothing (decay):

$$\mathbf{C}(t + \Delta t) = \mathbf{C}(t) + (\mathbf{C}_{\text{des}}(t) - \mathbf{C}(t)) \cdot (1 - e^{-\lambda \Delta t})$$

Where $\lambda = 9.0\text{ s}^{-1}$ is the tracking responsiveness coefficient.

### 4.2 LookAt View Matrix ($V$)
The View Matrix transforms world-space coordinates into the camera's local coordinate frame $(\mathbf{u}, \mathbf{v}, \mathbf{w})$ centered at camera position $\mathbf{e}$ looking toward target $\mathbf{g}$:

$$\mathbf{f} = \frac{\mathbf{g} - \mathbf{e}}{\|\mathbf{g} - \mathbf{e}\|}, \quad \mathbf{s} = \frac{\mathbf{f} \times \mathbf{u}_{\text{world}}}{\|\mathbf{f} \times \mathbf{u}_{\text{world}}\|}, \quad \mathbf{u} = \mathbf{s} \times \mathbf{f}$$

$$V = \begin{bmatrix} s_x & s_y & s_z & -\mathbf{s} \cdot \mathbf{e} \\ u_x & u_y & u_z & -\mathbf{u} \cdot \mathbf{e} \\ -f_x & -f_y & -f_z & \mathbf{f} \cdot \mathbf{e} \\ 0 & 0 & 0 & 1 \end{bmatrix}$$

### 4.3 Perspective Projection Matrix ($P$)
Converts the viewing frustum defined by vertical field-of-view $\theta = 55^\circ$, aspect ratio $a = \frac{W}{H}$, near plane $z_{\text{near}} = 0.1$, and far plane $z_{\text{far}} = 150.0$ into canonical clip space:

$$P = \begin{bmatrix} \frac{1}{a \tan(\theta/2)} & 0 & 0 & 0 \\ 0 & \frac{1}{\tan(\theta/2)} & 0 & 0 \\ 0 & 0 & -\frac{z_{\text{far}} + z_{\text{near}}}{z_{\text{far}} - z_{\text{near}}} & -\frac{2 z_{\text{far}} z_{\text{near}}}{z_{\text{far}} - z_{\text{near}}} \\ 0 & 0 & -1 & 0 \end{bmatrix}$$

### 4.4 Non-Linear Trauma Screen Shake
When the player collides with an obstacle (e.g., small hurdle stumble or medium barrier impact), the engine injects trauma $T \in [0, 1]$. To mirror physical trauma response, the displacement magnitude scales quadratically ($S = T^2$), while multi-frequency trigonometric harmonics perturb camera pitch, yaw, roll, and translation:

$$\Delta \mathbf{e}_{\text{shake}} = T^2 \begin{bmatrix} A_x \sin(\omega_1 t) \\ A_y \cos(\omega_2 t) \\ A_z \sin(\omega_3 t) \end{bmatrix}, \quad T(t + \Delta t) = \max(0, T(t) - \gamma \Delta t)$$

---

## 5. ILLUMINATION & SHADING MODELS

The lighting system in `standard.frag` evaluates the complete **Blinn-Phong reflection model**, augmented with hemispheric ambient lighting, Fresnel rim lighting, and distance fog.

```
            Light Source (L)           Viewer (V)
                   \                       /
                    \                     /
                     \       Normal (N)  /
                      \          |      /
                       \         |     /
                        \   H    |    /
                         \  |    |   /
                          \ |    |  /
                           \|    | /
        ---------------------\---|/---------------------
                             Surface
```

### 5.1 Ambient Reflection (Hemispheric Sky/Ground Ambient)
Rather than a flat constant, ambient light simulates atmospheric ground bounce and sky illumination:

$$I_{\text{ambient}} = \mathbf{k}_a \circ \mathbf{C}_{\text{ambient}}$$

### 5.2 Lambertian Diffuse Reflection
Models ideal matte reflection according to Lambert's Cosine Law:

$$I_{\text{diffuse}} = \max(\mathbf{N} \cdot \mathbf{L}, 0) \cdot (\mathbf{k}_d \circ \mathbf{C}_{\text{light}})$$

Where $\mathbf{N}$ is the unit surface normal and $\mathbf{L}$ is the normalized direction vector to the light source.

### 5.3 Blinn-Phong Specular Reflection
Improves upon the original Phong model by computing the **Halfway Vector** $\mathbf{H}$ between the light direction $\mathbf{L}$ and view direction $\mathbf{V}$:

$$\mathbf{H} = \frac{\mathbf{L} + \mathbf{V}}{\|\mathbf{L} + \mathbf{V}\|}$$

$$I_{\text{specular}} = k_s \cdot \max(\mathbf{N} \cdot \mathbf{H}, 0)^\alpha \cdot \mathbf{C}_{\text{light}}$$

Where $\alpha$ is the surface specular shininess exponent (e.g., $\alpha = 80$ for Elsa's crystalline ice; $\alpha = 24$ for Simba's fur).

### 5.4 Fresnel Rim Lighting (Disney Character Contour Glow)
To provide animated Disney character silhouettes that pop against the background, the shader calculates an inverted view-angle factor:

$$I_{\text{rim}} = k_{\text{rim}} \cdot (1 - \max(\mathbf{N} \cdot \mathbf{V}, 0))^3 \cdot \mathbf{C}_{\text{light}}$$

### 5.5 Atmospheric Distance Fog Blending
To simulate atmospheric perspective and seamlessly disguise geometry streaming at the horizon:

$$f = \text{clamp}\left(\frac{d - d_{\text{near}}}{d_{\text{far}} - d_{\text{near}}}, 0, 1\right)$$

$$\mathbf{C}_{\text{final}} = (1 - f)\mathbf{C}_{\text{lit}} + f \mathbf{C}_{\text{fog}}$$

---

## 6. THE EIGHT DISNEY WORLDS & ATMOSPHERIC LIGHTING PRESETS

| World ID | Story World | Hero Character | Pursuing Villain | Dominant Light | Ambient Tone | Fog Range |
|---|---|---|---|---|---|---|
| **0** | **Cinderella's Royal Palace** | Cinderella | Lady Tremaine | Golden Sunlight (`#FFF5E0`) | Royal Indigo (`#59617A`) | 28m – 95m |
| **1** | **Snow White's Enchanted Forest** | Snow White | Evil Queen | Canopy Dappled (`#EBFAC9`) | Deep Moss (`#385940`) | 22m – 85m |
| **2** | **Agrabah Desert Streets** | Aladdin | Jafar | Amber Sunset (`#FFD199`) | Terracotta (`#734D40`) | 32m – 110m |
| **3** | **Kingdom of Corona** | Rapunzel | Mother Gothel | Warm Lantern (`#FFEB99`) | Twilight Purple (`#61476B`) | 25m – 90m |
| **4** | **Pride Lands of Africa** | Simba | Scar | Savannah Sun (`#FFE0AD`) | Ochre Earth (`#6B5738`) | 35m – 115m |
| **5** | **Atlantica Underwater Realm** | Ariel | Ursula | Shimmering Aqua (`#A6F2FF`) | Deep Ocean (`#2E618C`) | 20m – 75m |
| **6** | **Neverland Pirate Cove** | Peter Pan | Captain Hook | Moonlit Cyan (`#C0E0FF`) | Midnight Navy (`#33406B`) | 28m – 95m |
| **7** | **Arendelle Frozen Fjord** | Elsa | Prince Hans | Glacial White (`#EBF5FF`) | Crystalline Ice (`#59739E`) | 25m – 100m |

---

## 7. ORGANIC 3D MESH GENERATION & PROCEDURAL MODELING

To strictly satisfy the requirement for high-detail humanoid 3D models rather than blocky/Minecraft-style cubes, the engine features an organic geometry synthesis system (`OrganicMesh.cpp`):

1. **UV Ellipsoid Parametric Generator:**
   $$x(\theta, \phi) = r_x \sin(\phi) \cos(\theta), \quad y(\phi) = r_y \cos(\phi), \quad z(\theta, \phi) = r_z \sin(\phi) \sin(\theta)$$
   Used to sculpt character torsos, craniums, and natural muscle contours.
2. **Tapered Cylindrical Limb Extrusion:**
   Connects joint centers along skeletal bone vectors, allowing seamless upper/lower arms and legs with interpolated radii $r_{\text{base}}$ and $r_{\text{top}}$.
3. **Expressive Disney Facial Topology:**
   Constructs multi-layered curved meshes for head, facial skin, sculpted eyes (sclera, colored iris, dark pupil), contoured eyebrows, and expressive mouth curves.
4. **Flowing Cloth & Royal Garment Algorithms:**
   Generates sinusoidal fluted wave skirts and ballgowns:
   $$R(\theta, v) = \text{lerp}(r_{\text{waist}}, r_{\text{bottom}}, v^{1.4}) \cdot (1 + 0.08 \sin(12 \theta))$$

---

## 8. SKELETAL ANIMATION FINITE STATE MACHINE (14 STATES)

```
                 +-------------------+
                 |       IDLE        |
                 +-------------------+
                           |
                           v
        +---------------> RUNNING <---------------+
        |                  |   |                  |
        |       +----------+   +----------+       |
        |       |                         |       |
        |       v                         v       |
        |  JUMP ANTICIPATION           SLIDING ---+
        |       |                         |
        |       v                         |
        |    JUMPING                      |
        |       |                         |
        |       v                         |
        |    FALLING                      |
        |       |                         |
        |       v                         |
        |    LANDING ---------------------+
        |
        +---- DODGING (Lateral Lean)
        |
        +---- STUMBLING / HIT REACTION (Collision Tiers 1 & 2)
        |
        +---- POWER-UP ACTIVATION / VICTORY / DEFEAT (Capture)
```

The player controller implements all 14 mandatory animation states:
- **Running Cadence:** Sinusoidal leg swing, arm counter-balance, and vertical body bounce:
  $$y_{\text{bounce}} = |\sin(\omega_{\text{run}} t)| \cdot 0.16\text{ m}$$
- **Jump Anticipation & Squash/Stretch:**
  During the $60\text{ ms}$ launch window, the character compresses vertically ($s_y = 0.82$, $s_x = s_z = 1.10$) before springing into the jump arc ($s_y = 1.25$).
- **Sliding Compression:**
  The bounding box and character mesh compress vertically to $45\%$ height, enabling the runner to slide underneath Category B Overhead Barriers.

---

## 9. SPATIAL PARTITIONING & COLLISION DETECTION

### 9.1 Axis-Aligned Bounding Box (AABB) Intersection
Collision detection utilizes the **Separating Axis Theorem (SAT)** simplified for 3D Axis-Aligned Bounding Boxes. Two boxes $A$ and $B$ intersect if and only if they overlap along all three principal axes simultaneously:

$$\text{Intersects}(A, B) \iff \bigwedge_{i \in \{x, y, z\}} (A_{\min, i} \le B_{\max, i} \land A_{\max, i} \ge B_{\min, i})$$

### 9.2 3-Tier Obstacle Impact Response System
1. **Category A: Low Hurdles ($y \in [0.0, 0.75]$):**
   - *Clearance Rule:* Jump over ($y_{\text{player}} > 0.75$).
   - *Failure Consequence:* **Small Hit (Tier 1)**. Player enters `Stumbling` state; speed drops by $25\%$; camera trauma $+0.45$; pursuing villain surges forward by $4.2\text{ m}$.
2. **Category B: Overhead Barriers ($y \in [1.25, 2.45]$):**
   - *Clearance Rule:* Slide under ($y_{\text{player, top}} < 1.25$).
   - *Failure Consequence:* **Medium Hit (Tier 2)**. Breaks active magic shield; triggers heavy recoil (`HitReaction`); villain surges forward.
3. **Category C: Full Blockers ($y \in [0.0, 2.75]$ spanning entire lane):**
   - *Clearance Rule:* Lateral dodge to adjacent free lane (A/D keys).
   - *Failure Consequence:* **Large Fatal Crash (Tier 3)**. Triggers instant collapse, `Defeat` state, and cinematic villain capture framing.

---

## 10. REAL-TIME NON-TELEPORTING 4-TIER PURSUIT DYNAMICS

The villain pursues the runner continuously from behind, visible on screen through dynamic distance tiers:

```
  SAFE TIER (> 16m)           WARNING TIER (9m - 16m)        CRITICAL (3m - 9m)      CAUGHT (<= 2.2m)
[Villain in distance fog] ---> [Menacing stride visible] ---> [Reaching arms/staff] ---> [Capture Lunge]
```

- **Separation Equation:**
  $$\frac{d(\Delta z)}{dt} = v_{\text{player}} - v_{\text{villain}}$$
  Clean running gradually increases separation by $+0.85\text{ m/s}$ up to the $22\text{ m}$ cap. Obstacle stumbles instantly reduce separation.
- **Lateral Inertial Tracking:**
  $$x_{\text{villain}}(t + \Delta t) = x_{\text{villain}}(t) + (x_{\text{player}}(t) - x_{\text{villain}}(t)) \cdot (1 - e^{-k_{\text{chase}} \Delta t})$$
  Ensures the villain tracks player lane changes with realistic pursuit delay without snapping or teleporting.

---

## 11. CONCEPT-TO-CODE DIRECT MAPPING TABLE

| Computer Graphics Concept | Mathematical Formulation | Source File Reference |
|---|---|---|
| **Model Transformation ($M = T \cdot R \cdot S$)** | $M = T(\mathbf{t}) R(\theta) S(\mathbf{s})$ | `src/Player/Player.cpp` (L230-265) |
| **Normal Matrix** | $N = (M^{-1})^T$ | `assets/shaders/standard.vert` (L21-23) |
| **LookAt View Matrix ($V$)** | $V = \text{lookAt}(\mathbf{e}, \mathbf{g}, \mathbf{u})$ | `src/Engine/Camera.cpp` (L95-115) |
| **Perspective Projection ($P$)** | $P = \text{perspective}(\theta, a, z_n, z_f)$ | `src/Engine/Camera.cpp` (L118-120) |
| **Exponential Camera Damping** | $\mathbf{e}(t+\Delta t) = \text{lerp}(\mathbf{e}, \mathbf{e}_{\text{des}}, \alpha)$ | `src/Engine/Camera.cpp` (L60-80) |
| **Trauma Shake Decay** | $S = T^2, \quad \frac{dT}{dt} = -\gamma$ | `src/Engine/Camera.cpp` (L82-95) |
| **Blinn-Phong Specular ($\mathbf{H}$)** | $\mathbf{H} = \frac{\mathbf{L}+\mathbf{V}}{\|\mathbf{L}+\mathbf{V}\|}, \quad (\mathbf{N} \cdot \mathbf{H})^\alpha$ | `assets/shaders/standard.frag` (L43-46) |
| **Lambertian Diffuse** | $\max(\mathbf{N} \cdot \mathbf{L}, 0) \cdot \mathbf{C}_{\text{light}}$ | `assets/shaders/standard.frag` (L38-40) |
| **Fresnel Rim Lighting** | $(1 - \mathbf{N} \cdot \mathbf{V})^3 \cdot k_{\text{rim}}$ | `assets/shaders/standard.frag` (L48-52) |
| **Atmospheric Distance Fog** | $\text{mix}(\mathbf{C}_{\text{lit}}, \mathbf{C}_{\text{fog}}, f)$ | `assets/shaders/standard.frag` (L56-60) |
| **AABB Collision SAT** | $\bigwedge \text{overlap}_i(A, B)$ | `src/Player/Player.h` (L30-40) |
| **Skybox Infinite Horizon** | $z_{\text{clip}} = w_{\text{clip}}$ | `assets/shaders/skybox.vert` (L15-18) |
| **Alpha Blending & 2D Ortho** | $P_{\text{ortho}} = \text{ortho}(0, W, H, 0)$ | `src/UI/UIManager.cpp` (L55-70) |
| **4x2 World Selection Grid** | 8 simultaneous card widgets | `src/UI/WorldSelection.cpp` (L85-150) |
| **Visible Antagonist Frustum Framing** | Facing $-Z$ toward hero, $\pm 0.85$m lateral offset, $1.25\times$ scale | `src/Entities/Villain.cpp` (L135-155) |
| **Obstacle Early-Warning Radar** | Closest upcoming distance $\Delta z < 25$m | `src/Worlds/WorldManager.cpp` (L340-394) |
| **Dynamic Story World Progression** | State machine: 200 coins, score $\ge 150$, or $\Delta t \ge 30$s | `src/Worlds/WorldManager.cpp` (L395-425) |

---

## 12. ADVANCED GAMEPLAY & STORY GRAPHICS SYSTEMS

### A. Visible Pursuing Antagonist Oriented Toward the Hero
In traditional third-person endless runners, camera frustums frequently cull or occlude trailing antagonists. In our implementation:
1. **Frustum Placement & Hero Orientation:** The camera sits at eye position $\mathbf{e} = (0.0, 4.6, 8.8)$ relative to the player looking forward down $-Z$ toward $\mathbf{g} = (0.0, 1.3, -14.0)$. The villain pursues at distance $Z_{\text{chase}} \in [0.75, 4.6]$, situating the villain $4.2\text{m} \dots 8.0\text{m}$ directly in front of the camera lens, well within the vertical FOV frustum.
2. **Facing the Hero:** The villain is oriented facing $-Z$, looking directly at the hero/heroine ahead down the track, lunging with an aggressive pursuit lean ($\theta_x = -12^\circ \dots -24^\circ$) and forward-reaching arms.
3. **Shoulder-Flanking Lateral Offset:** A dynamic lateral offset $\Delta x = \pm 0.85\text{m}$ shifts the villain to the player's flank depending on the current lane, ensuring the player's avatar never occludes the villain.
4. **Looming Scale:** A uniform model matrix scale of $1.25\times$ renders the villain imposing, menacing, and unmistakable at all times.

### B. Stylized "Cute" Disney Aesthetics & Enhanced Animation Pipeline
1. **Cute Chibi & Fairy-Tale Facial Proportions:** All 8 Disney heroes are designed with adorable stylized proportions:
   - Slightly larger head ratio with cute button noses and sweet upturned smiles.
   - Large expressive Disney eyes with jewel-like iris gradients.
   - **Glossy Sparkle Eye Glints:** Dual white reflection spheres in the pupils creating a lively, enchanted sparkle.
   - **Rosy Blushing Cheeks:** Soft peachy-pink blush highlights under each eye.
2. **Enhanced Dynamic Sprint Animations:**
   - **Forward Athletic Lean:** $9^\circ$ sprint pitch leaning into the wind.
   - **Rhythmic Hip & Torso Counter-Twist:** $\pm 7^\circ$ oscillation with cadence.
   - **Joyful Sway Roll:** $\pm 4^\circ$ lateral roll.
   - **Volume-Preserving Squash and Stretch:** Preserves physical volume during footfalls and jumps ($s_x = s_z = 1/\sqrt{s_y}$).

### C. Proactive Obstacle Early-Warning System (HUD Radar)
To eliminate unfair "blind" collisions at high speeds, the engine queries the active obstacle spatial partition ahead of the player:
$$\Delta z = z_{\text{player}} - z_{\text{obstacle}}, \quad \Delta z \in [3.0\text{m}, 25.0\text{m}]$$
The HUD renders animated action prompts with category-coded visuals:
- **Ground Barrier (Hurdle):** Vibrant Amber badge: `[ JUMP! ]` (`[W]` / `[Space]`).
- **Overhead Barrier (High Bar):** Electric Cyan badge: `[ SLIDE! ]` (`[S]` / `[Down]`).
- **Full Blocker (Wall / Carriage / Ice):** Pulsing Crimson badge: `[ DODGE LEFT / RIGHT! ]` (`[A]` / `[D]`).

### D. Dynamic Story World Progression (200 Coins Milestone)
1. **Disney Story Lore:** Every Disney world integrates authentic movie quotes, villain taunts, and story objectives (e.g., Cinderella escaping Lady Tremaine before midnight, Aladdin navigating Agrabah rooftops, Elsa gliding across Arendelle ice floes).
2. **Multi-Condition World Progression:** Players dynamically journey through all 8 Disney worlds during a continuous run without interrupting track streaming. When reaching:
   - **200 Coins Collected** in the current story world, OR
   - **150 Score Points** in the current story world, OR
   - **30 Seconds** of survival time,
   the engine seamlessly morphs the road materials, lighting parameters, and character/villain models to the next Disney story world while displaying a chapter celebration banner.

### E. Disney Voice Narration & Smooth Cosine Lighting Crossfade
1. **Interactive World Selection Voice Briefing:**
   On the 4x2 World Selection home screen, highlighting or clicking any Disney world triggers an asynchronous voice narration welcoming the player to that specific world and providing a brief of the hero, the pursuing villain, and the story objective (e.g., *"Welcome to Cinderella's Royal Palace! Play as Cinderella and escape Lady Tremaine. Collect sparkling glass slippers, activate the fairy godmother's magic shield, and race to the pumpkin carriage before the clock strikes twelve!"*).
2. **Smooth Cosine Lighting & Atmospheric Crossfade:**
   During the 4.2-second transition between story chapters, the lighting engine applies smooth cosine interpolation:
   $$\tilde{t} = \frac{1}{2} \left(1 - \cos\left(\pi \frac{4.2 - t_{\text{timer}}}{4.2}\right)\right)$$
   Interpolating $\mathbf{C}_{\text{skyTop}}, \mathbf{C}_{\text{skyBottom}}, \mathbf{C}_{\text{fog}}, \mathbf{C}_{\text{ambient}}, \mathbf{C}_{\text{light}}$ and fog distances ensures silky-smooth transitions without visual popping.

---

## 13. COMPILATION & EXECUTION GUIDE

### Option A: Using Code::Blocks IDE (Windows)
1. Launch **Code::Blocks**.
2. Go to **File -> Open...** and select `Disney_Run_Through_Stories.cbp`.
3. In the compiler toolbar, select the **Release** or **Debug** target.
4. Click **Build and Run** (`F9`).
   - The `.cbp` project automatically configures include paths (`include`, `src`), library directories (`lib`), compiler flags (`-std=c++17 -Wall -O2`), and linker dependencies (`-lglfw3 -lopengl32 -lgdi32 -lwinmm`).

### Option B: Command-Line One-Click Build (`build.bat`)
Open Command Prompt or PowerShell in `Disney_Run_Through_Stories/`:
```bat
build.bat
```
To launch the compiled game:
```bat
run.bat
```

---

## 14. CONCLUSION
*Disney: Run Through the Stories* stands as an exhaustive, self-contained educational demonstration of modern computer graphics. By unifying geometric transformations, organic parametric surface generation, custom GLSL lighting shaders, non-linear camera dynamics, and real-time collision response in native C++ and OpenGL 3.3 Core Profile, the project fulfills all theoretical and practical demands of the **Fundamentals of Computer Graphics (FCG)** curriculum.
