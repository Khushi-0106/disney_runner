"""
main.py - Disney: Run Through the Stories (Upgraded Production Edition).
Integrates:
- Centralized Game State Machine (Main Menu, Character Select, Playing, Paused, Game Over, Victory, How to Play, Settings).
- Full 8-World Disney Engine (Cinderella, Snow White, Aladdin, Tangled, Lion King, Little Mermaid, Peter Pan, Frozen).
- Character Selection Carousel before starting gameplay.
- Advanced 14-State Character Animation Pipeline (Idle, Run, Jump, Mid-air, Landing, Slide, Lane Bank, Stumble, React, Victory, Defeat).
- Dynamic 4-Tier Villain Pursuit Engine (Safe, Warning, Critical, Cinematic Caught).
- Built-in Procedural Audio Synthesizer and Sound System.
- Modern 2D Heads-Up Display with drop-shadow typography and telemetry overlay.
- Seamless 2-second crossfade world transitions.
"""

import sys
import argparse
from pathlib import Path
import glfw
import numpy as np

# Ensure project root is in Python sys.path
PROJECT_ROOT = Path(__file__).resolve().parent
if str(PROJECT_ROOT) not in sys.path:
    sys.path.insert(0, str(PROJECT_ROOT))

from config import settings
from engine.window import Window
from engine.renderer import Renderer
from engine.shader import ShaderProgram
from engine.camera import Camera
from worlds.track import Track
from worlds.world_config import WORLDS, get_world, get_all_worlds
from worlds.world_manager import WorldManager
from worlds.transition import WorldTransition
from player.player import Player
from entities.villain import Villain
from entities.obstacle import ObstacleMeshCache, ObstacleType
from entities.collectible import CollectibleMeshCache
from entities.powerup import PowerUpMeshCache, PowerUpType
from systems.collision import CollisionSystem
from systems.scoring import ScoreManager
from systems.spawning import SpawningManager
from systems.chase import ChaseManager, STATE_CAUGHT, STATE_CRITICAL, STATE_WARNING, STATE_SAFE
from systems.powerup import PowerUpManager
from systems.input import InputManager, GameState
from systems.audio import AudioManager
from ui.hud import HUD


def parse_arguments() -> argparse.Namespace:
    """Parse command line arguments for interactive or automated execution."""
    parser = argparse.ArgumentParser(description="Disney - Run Through the Stories (Production Upgrade)")
    parser.add_argument(
        "--frames",
        type=int,
        default=None,
        help="Run for a specific number of frames then exit (useful for automated testing)"
    )
    parser.add_argument(
        "--duration",
        type=float,
        default=None,
        help="Run for a specific duration in seconds then exit"
    )
    parser.add_argument(
        "--world-duration",
        type=float,
        default=None,
        help="Duration in seconds per world (defaults to 60.0)"
    )
    parser.add_argument(
        "--seed",
        type=int,
        default=None,
        help="Optional random seed for deterministic obstacle/collectible spawning"
    )
    parser.add_argument(
        "--debug",
        action="store_true",
        default=True,
        help="Enable HUD debug statistics overlay and logging"
    )
    parser.add_argument(
        "--start-playing",
        action="store_true",
        default=False,
        help="Start immediately in gameplay state instead of Main Menu"
    )
    return parser.parse_args()


class GameApp:
    """Coordinates gameplay loop, multi-world transitions, spawning, HUD, and input."""

    def __init__(self, args: argparse.Namespace):
        self.args = args

        # 1. Window & Context
        self.window = Window(
            width=settings.WINDOW_WIDTH,
            height=settings.WINDOW_HEIGHT,
            title="Disney - Run Through the Stories [Production Upgrade]",
            vsync=settings.VSYNC
        )

        # 2. Camera
        self.camera = Camera(
            position=settings.CAMERA_POS,
            target=settings.CAMERA_TARGET,
            up=settings.CAMERA_UP,
            fov=settings.DEFAULT_FOV,
            aspect_ratio=self.window.width / self.window.height,
            near=settings.NEAR_CLIP,
            far=settings.FAR_CLIP,
            offset=settings.CAMERA_OFFSET,
            smooth_speed=settings.CAMERA_SMOOTH_SPEED
        )

        # 3. Renderer & Shaders
        self.renderer = Renderer(clear_color=settings.SKY_COLOR)
        vertex_path = settings.SHADERS_DIR / "cube_vertex.glsl"
        fragment_path = settings.SHADERS_DIR / "cube_fragment.glsl"
        self.shader = ShaderProgram(vertex_path, fragment_path)

        # 4. Multi-World Management System
        w_dur = self.args.world_duration if self.args.world_duration is not None else getattr(settings, "WORLD_DURATION", 60.0)
        self.world_mgr = WorldManager(world_duration=w_dur)
        self.transition = WorldTransition()

        # 5. Endless Road Track
        self.track = Track(
            num_segments=settings.NUM_SEGMENTS,
            segment_length=settings.SEGMENT_LENGTH,
            speed=settings.ROAD_SPEED
        )

        # 6. Animated 3D Characters (Player & Villain)
        self.player = Player()
        self.villain = Villain()
        self.chase_mgr = ChaseManager()

        # 7. Gameplay Systems
        self.score_mgr = ScoreManager(base_speed=settings.ROAD_SPEED)
        self.spawner = SpawningManager(seed=self.args.seed)
        self.collision_sys = CollisionSystem()
        self.powerup_mgr = PowerUpManager()

        # 8. Centralized Input, State Machine, and Audio Engine
        self.input_mgr = InputManager()
        self.audio = AudioManager.get()

        # Menu navigation indices
        self.menu_selected_idx = 0
        self.char_select_idx = 0
        self.pause_selected_idx = 0
        self.lives = 0
        self.invulnerable_timer = 0.0
        self.warning_banner_timer = 0.0
        self.warning_banner_msg = ""
        self.warning_banner_color = (255, 200, 50, 255)

        # Initial game state routing
        is_automated = (self.args.frames is not None) or (self.args.duration is not None) or self.args.start_playing
        if is_automated:
            self.input_mgr.set_state(GameState.PLAYING)
            self.player.animation.set_idle(False)
        else:
            self.input_mgr.set_state(GameState.MAIN_MENU)
            self.player.animation.set_idle(True)

        # Initialize GPU caches for active world
        initial_world = self.world_mgr.current_world
        CollectibleMeshCache.get().init_mesh(initial_world.index, initial_world)
        PowerUpMeshCache.get().init_meshes(initial_world.index, initial_world)
        ObstacleMeshCache.get().init_meshes(
            initial_world.obstacle_primary,
            initial_world.obstacle_secondary,
            initial_world.obstacle_stripe
        )

        # Register World Change Callback across all systems
        self.world_mgr.subscribe(self._on_world_changed)

        # 9. Modern 2D Heads-Up Display
        self.hud = HUD(self.window.width, self.window.height)
        self.show_debug = getattr(self.args, "debug", True)

        # Register GLFW Callbacks
        self.window.add_resize_callback(self._on_resize)
        self.window.add_key_callback(self.input_mgr.on_key_event)
        self.window.add_mouse_button_callback(self.input_mgr.on_mouse_button_event)

        # Register Semantic Input Actions
        self._bind_input_actions()

    def _on_resize(self, width: int, height: int) -> None:
        self.camera.set_aspect_ratio(width, height)
        self.hud.on_resize(width, height)

    def _on_world_changed(self, new_world) -> None:
        """Propagate world change to all graphics and gameplay components."""
        self.track.apply_world_config(new_world)
        self.player.apply_world_config(new_world)
        self.villain.apply_world_config(new_world)
        self.spawner.current_world_index = new_world.index
        CollectibleMeshCache.get().refresh_for_world(new_world.index, new_world)
        PowerUpMeshCache.get().refresh_for_world(new_world.index, new_world)
        ObstacleMeshCache.get().refresh_for_world(new_world)

        # Update existing spawned collectible meshes in-place
        new_col_mesh = CollectibleMeshCache.get().get_mesh()
        for item in self.spawner.collectibles:
            item.mesh = new_col_mesh

        if self.input_mgr.state == GameState.PLAYING:
            self.audio.play_world_voice(new_world.index)

    def _bind_input_actions(self) -> None:
        """Binds high-level input actions to game methods."""
        # Global
        self.input_mgr.register_callback("toggle_debug", self._toggle_debug)
        self.input_mgr.register_callback("toggle_mute", self._toggle_mute)

        # Gameplay
        self.input_mgr.register_callback("move_left", self._action_move_left)
        self.input_mgr.register_callback("move_right", self._action_move_right)
        self.input_mgr.register_callback("jump", self._action_jump)
        self.input_mgr.register_callback("slide", self._action_slide)
        self.input_mgr.register_callback("pause", self._action_pause)

        # Main Menu
        self.input_mgr.register_callback("menu_up", self._action_menu_up)
        self.input_mgr.register_callback("menu_down", self._action_menu_down)
        self.input_mgr.register_callback("menu_select", self._action_menu_select)
        self.input_mgr.register_callback("exit_game", self._action_exit)

        # Character Select
        self.input_mgr.register_callback("char_prev", self._action_char_prev)
        self.input_mgr.register_callback("char_next", self._action_char_next)
        self.input_mgr.register_callback("char_confirm", self._action_char_confirm)
        self.input_mgr.register_callback("menu_back", self._action_menu_back)

        # Pause Menu
        self.input_mgr.register_callback("pause_up", self._action_pause_up)
        self.input_mgr.register_callback("pause_down", self._action_pause_down)
        self.input_mgr.register_callback("pause_select", self._action_pause_select)
        self.input_mgr.register_callback("resume", self._action_resume)

        # Game Over / Victory
        self.input_mgr.register_callback("retry", self._action_retry)
        self.input_mgr.register_callback("return_menu", self._action_return_menu)

    # -------------------------------------------------------------------------
    # Input Action Handlers
    # -------------------------------------------------------------------------

    def _toggle_debug(self) -> None:
        self.show_debug = not self.show_debug
        print(f"HUD Debug Overlay: {'ON' if self.show_debug else 'OFF'}")

    def _toggle_mute(self) -> None:
        is_muted = self.audio.toggle_mute()
        print(f"[AUDIO] Sound Muted: {is_muted}")

    def _action_move_left(self) -> None:
        if self.player.move_left():
            self.audio.play("lane")

    def _action_move_right(self) -> None:
        if self.player.move_right():
            self.audio.play("lane")

    def _action_jump(self) -> None:
        if self.player.jump():
            self.audio.play("jump")

    def _action_slide(self) -> None:
        if self.player.slide():
            self.audio.play("slide")

    def _action_pause(self) -> None:
        if self.input_mgr.state == GameState.PLAYING:
            self.input_mgr.set_state(GameState.PAUSED)
            self.pause_selected_idx = 0
            self.audio.play("menu_nav")

    def _action_resume(self) -> None:
        if self.input_mgr.state == GameState.PAUSED:
            self.input_mgr.set_state(GameState.PLAYING)
            self.audio.play("menu_select")

    def _action_menu_up(self) -> None:
        self.menu_selected_idx = (self.menu_selected_idx - 1) % 5
        self.audio.play("menu_nav")

    def _action_menu_down(self) -> None:
        self.menu_selected_idx = (self.menu_selected_idx + 1) % 5
        self.audio.play("menu_nav")

    def _action_menu_select(self) -> None:
        self.audio.play("menu_select")
        if self.menu_selected_idx == 0:  # Play Game
            self.start_game_with_world(self.char_select_idx)
        elif self.menu_selected_idx == 1:  # Character Select
            self.input_mgr.set_state(GameState.CHARACTER_SELECT)
            self._preview_selected_character()
        elif self.menu_selected_idx == 2:  # How to Play
            self.input_mgr.set_state(GameState.HOW_TO_PLAY)
        elif self.menu_selected_idx == 3:  # Settings
            self.input_mgr.set_state(GameState.SETTINGS)
        elif self.menu_selected_idx == 4:  # Exit
            glfw.set_window_should_close(self.window.window, True)

    def _action_char_prev(self) -> None:
        self.char_select_idx = (self.char_select_idx - 1) % len(WORLDS)
        self.audio.play("menu_nav")
        self._preview_selected_character()

    def _action_char_next(self) -> None:
        self.char_select_idx = (self.char_select_idx + 1) % len(WORLDS)
        self.audio.play("menu_nav")
        self._preview_selected_character()

    def _preview_selected_character(self) -> None:
        target_world = get_world(self.char_select_idx)
        self.player.apply_world_config(target_world)
        self.villain.apply_world_config(target_world)
        self.player.animation.set_idle(True)
        self.audio.play_world_voice(self.char_select_idx)

    def _action_char_confirm(self) -> None:
        self.audio.play("menu_select")
        self.start_game_with_world(self.char_select_idx)

    def _action_menu_back(self) -> None:
        self.audio.play("menu_nav")
        self.input_mgr.set_state(GameState.MAIN_MENU)
        self.player.animation.set_idle(True)

    def _action_pause_up(self) -> None:
        self.pause_selected_idx = (self.pause_selected_idx - 1) % 4
        self.audio.play("menu_nav")

    def _action_pause_down(self) -> None:
        self.pause_selected_idx = (self.pause_selected_idx + 1) % 4
        self.audio.play("menu_nav")

    def _action_pause_select(self) -> None:
        self.audio.play("menu_select")
        if self.pause_selected_idx == 0:  # Resume
            self.input_mgr.set_state(GameState.PLAYING)
        elif self.pause_selected_idx == 1:  # Restart
            self.restart()
            self.input_mgr.set_state(GameState.PLAYING)
        elif self.pause_selected_idx == 2:  # Main Menu
            self.input_mgr.set_state(GameState.MAIN_MENU)
            self.player.animation.set_idle(True)
        elif self.pause_selected_idx == 3:  # Toggle Mute
            self._toggle_mute()

    def _action_retry(self) -> None:
        self.audio.play("menu_select")
        self.restart()
        self.input_mgr.set_state(GameState.PLAYING)

    def _action_return_menu(self) -> None:
        self.audio.play("menu_nav")
        self.input_mgr.set_state(GameState.MAIN_MENU)
        self.player.animation.set_idle(True)

    def _action_exit(self) -> None:
        glfw.set_window_should_close(self.window.window, True)

    # -------------------------------------------------------------------------
    # Game Loop & State Control
    # -------------------------------------------------------------------------

    def start_game_with_world(self, world_index: int) -> None:
        """Starts gameplay immediately in the selected Disney world."""
        self.world_mgr.jump_to_world(world_index)
        self.restart()
        self.input_mgr.set_state(GameState.PLAYING)
        self.player.animation.set_idle(False)
        w = self.world_mgr.current_world
        print(f"[GAME] Started Disney Run as {w.runner_name} in {w.name} vs {w.villain_name}!")

    def restart(self) -> None:
        """Resets all simulation and gameplay systems for a clean run."""
        self.score_mgr.reset()
        self.chase_mgr.reset()
        self.powerup_mgr.reset()
        self.transition.abort()
        self.spawner.reset(seed=self.args.seed)
        self.lives = 0
        self.invulnerable_timer = 0.0
        self.warning_banner_timer = 0.0
        self.warning_banner_msg = ""

        self.player.movement.current_lane = settings.PLAYER_START_LANE
        self.player.movement.x = 0.0
        self.player.movement.target_x = 0.0
        self.player.movement.y = 0.0
        self.player.movement.velocity_y = 0.0
        self.player.movement.is_grounded = True
        self.player.movement.state = "running"
        self.player.movement.slide_timer = 0.0

        self.player.animation.set_caught(False)
        self.player.animation.set_victory(False)
        self.player.animation.set_idle(False)
        self.camera.set_cinematic_capture(False)

        self.villain.reset()
        w = self.world_mgr.current_world
        self._on_world_changed(w)

    def run(self) -> int:
        print("=" * 65)
        print("Disney: Run Through the Stories - Upgraded Production Edition")
        print("=" * 65)
        print("Controls:")
        print("  [A] / [Left Arrow]   : Move Left (Lane -1)")
        print("  [D] / [Right Arrow]  : Move Right (Lane +1)")
        print("  [W] / [Up] / [Space] : Jump (Over Hurdles & Barriers)")
        print("  [S] / [Down Arrow]   : Slide (Under Overhead High Bars)")
        print("  [P] / [ESC]          : Pause / Resume")
        print("  [M]                  : Toggle Mute (Audio ON / OFF)")
        print("  [F3]                 : Toggle Debug Telemetry Overlay")
        print("=" * 65)

        frame_count = 0
        elapsed_total = 0.0
        last_debug_log = 0.0

        try:
            while not self.window.should_close():
                dt = self.window.update_delta_time()
                elapsed_total += dt
                frame_count += 1

                # Poll Gamepad if connected
                self.input_mgr.poll_gamepad()

                current_state = self.input_mgr.state

                # =============================================================
                # STATE: PLAYING
                # =============================================================
                if current_state == GameState.PLAYING:
                    # 1. World Management & Seamless Transitions (Timed & Score-Triggered)
                    should_transition = self.world_mgr.update(dt, current_score=self.score_mgr.score)
                    if should_transition and not self.transition.is_active:
                        from_w = self.world_mgr.current_world
                        to_w = get_world(self.world_mgr.current_index + 1)
                        t_dur = min(2.0, self.world_mgr.world_duration * 0.4)
                        self.transition.start(from_w, to_w, duration=t_dur)

                    if self.transition.is_active:
                        switch_fired = self.transition.update(dt)
                        if switch_fired:
                            self.world_mgr.advance_world(current_score=self.score_mgr.score)
                            # Check Victory milestone (completed all 8 worlds)
                            if self.world_mgr.total_transitions >= 8:
                                print("[VICTORY] All 8 Disney Story Worlds Cleared!")
                                self.input_mgr.set_state(GameState.VICTORY)
                                self.player.animation.set_victory(True)
                                self.audio.play("victory")

                    # 2. Gameplay Updates (Physics, Movement, Spawning, Chase)
                    self.score_mgr.update(dt)
                    current_speed = self.score_mgr.current_speed

                    self.track.speed = current_speed
                    self.track.update(dt)
                    self.spawner.update(current_speed, dt)

                    self.player.update(dt)

                    chase_state = self.chase_mgr.update(dt)
                    if chase_state == STATE_CAUGHT:
                        villain_name = self.world_mgr.current_world.villain_name.upper()
                        print(f"[GAME OVER] Caught by {villain_name}!")
                        self.score_mgr.trigger_game_over(reason=f"CAUGHT BY {villain_name}!")
                        self.villain.animation.trigger_caught()
                        self.player.animation.set_caught(True)
                        self.input_mgr.set_state(GameState.GAME_OVER)
                        self.audio.play("game_over")

                    self.villain.update(
                        player_x=self.player.movement.x,
                        player_z=self.player.movement.z,
                        chase_distance=self.chase_mgr.current_distance,
                        proximity_ratio=self.chase_mgr.proximity_ratio,
                        delta_time=dt
                    )

                    # PowerUp Manager Update
                    expired_powerups = self.powerup_mgr.update(dt)
                    if "double_score" in expired_powerups or "world_ability" in expired_powerups:
                        if not self.powerup_mgr.is_active(PowerUpType.DOUBLE_SCORE) and not (
                            self.powerup_mgr.is_active(PowerUpType.WORLD_ABILITY) and
                            getattr(self.world_mgr.current_world, "ability_type", "") == "ocean_surge"
                        ):
                            self.score_mgr.reset_multiplier()

                    # Active World Abilities
                    active_w = self.powerup_mgr.get_active(PowerUpType.WORLD_ABILITY)
                    active_w_type = getattr(self.world_mgr.current_world, "ability_type", "") if active_w else ""

                    if active_w and active_w_type == "glass_slipper_grace":
                        self.chase_mgr.push_back(1.2 * dt)

                    is_magnet_active = (
                        self.powerup_mgr.is_active(PowerUpType.TREASURE_MAGNET) or
                        (active_w and active_w_type in ("apple_surge", "ocean_surge"))
                    )
                    if is_magnet_active:
                        mag_radius = 18.0 if active_w_type in ("apple_surge", "ocean_surge") else 14.0
                        self.collision_sys.apply_magnet_attraction(
                            self.player.movement.x,
                            self.player.movement.y,
                            self.player.movement.z,
                            self.spawner.collectibles,
                            dt,
                            radius=mag_radius,
                            speed=28.0 if active_w_type else 25.0
                        )

                    if active_w and active_w_type == "sun_radiance":
                        self.chase_mgr.push_back(0.8 * dt)

                    if self.invulnerable_timer > 0.0:
                        self.invulnerable_timer = max(0.0, self.invulnerable_timer - dt)
                    if self.warning_banner_timer > 0.0:
                        self.warning_banner_timer = max(0.0, self.warning_banner_timer - dt)

                    # Collision: Obstacles (Graze Warning vs Complete Crash + Extra Heart Life)
                    hit_obstacle = self.collision_sys.check_player_obstacles(
                        self.player, self.spawner.obstacles
                    )
                    if hit_obstacle is not None:
                        hit_obstacle.has_collided = True

                        if self.invulnerable_timer > 0.0:
                            hit_obstacle = None
                        # Character Abilities Immunity Checks
                        elif active_w and active_w_type == "carpet_flight" and hit_obstacle.obstacle_type in (
                            ObstacleType.GROUND_BARRIER, ObstacleType.OVERHEAD_BARRIER
                        ):
                            hit_obstacle = None
                        elif active_w and active_w_type == "pixie_flight" and hit_obstacle.obstacle_type == ObstacleType.GROUND_BARRIER:
                            hit_obstacle = None
                        elif active_w and active_w_type == "roar_pride" and hit_obstacle.obstacle_type == ObstacleType.GROUND_BARRIER:
                            hit_obstacle = None
                        elif active_w and active_w_type == "sun_radiance" and hit_obstacle.obstacle_type != ObstacleType.FULL_BLOCKER:
                            hit_obstacle = None
                        elif self.powerup_mgr.is_active(PowerUpType.MAGIC_SHIELD) or (
                            active_w and active_w_type in ("glass_slipper_grace", "ice_barrier", "frost_barrier")
                        ):
                            consumed = self.powerup_mgr.consume_shield()
                            if consumed:
                                self.audio.play("shield_hit")
                                self.camera.add_trauma(0.45)
                                if hit_obstacle.obstacle_type == ObstacleType.FULL_BLOCKER:
                                    self.chase_mgr.push_closer(3.0)
                                    self.player.animation.trigger_stumble()
                                hit_obstacle = None

                    if hit_obstacle is not None:
                        obs_type = hit_obstacle.obstacle_type
                        p_min, p_max = self.player.movement.get_bounding_box()
                        o_min, o_max = hit_obstacle.get_bounding_box()
                        overlap_x = float(min(p_max[0], o_max[0]) - max(p_min[0], o_min[0]))
                        overlap_y = float(min(p_max[1], o_max[1]) - max(p_min[1], o_min[1]))

                        # Slight Touch / Graze -> Warning only!
                        is_slight_touch = (overlap_x < 0.34 or overlap_y < 0.26) and (
                            obs_type != ObstacleType.FULL_BLOCKER or overlap_x < 0.28
                        )

                        if is_slight_touch:
                            self.player.animation.trigger_stumble()
                            self.score_mgr.apply_speed_penalty(factor=0.72, duration=1.0)
                            self.camera.add_trauma(0.35)
                            self.invulnerable_timer = 0.8
                            self.audio.play("stumble")
                            self.warning_banner_timer = 1.8
                            self.warning_banner_msg = "OBSTACLE GRAZE WARNING! WATCH OUT!"
                            self.warning_banner_color = (255, 200, 50, 255)
                            caught = self.chase_mgr.push_closer(2.0)
                            if caught:
                                self.camera.set_cinematic_capture(True)
                                villain_name = self.world_mgr.current_world.villain_name.upper()
                                self.score_mgr.trigger_game_over(reason=f"CAUGHT BY {villain_name}!")
                                self.villain.animation.trigger_caught()
                                self.player.animation.set_caught(True)
                                self.input_mgr.set_state(GameState.GAME_OVER)
                                self.audio.play("game_over")
                        else:
                            # Complete Crash! Check Extra Heart Lives first!
                            if self.lives > 0:
                                self.lives -= 1
                                self.invulnerable_timer = 2.0
                                self.player.animation.trigger_hit_reaction()
                                self.score_mgr.apply_speed_penalty(factor=0.65, duration=1.2)
                                self.camera.add_trauma(0.55)
                                self.audio.play("shield_hit")
                                self.warning_banner_timer = 2.2
                                self.warning_banner_msg = f"HEART SAVED YOU! ({self.lives} LIVES LEFT)"
                                self.warning_banner_color = (255, 85, 115, 255)
                            else:
                                # No lives left -> Complete Crash ends the game!
                                self.camera.add_trauma(1.0)
                                self.camera.set_cinematic_capture(True)
                                self.chase_mgr.on_mistake(is_fatal=True)
                                self.villain.animation.trigger_caught()
                                self.player.animation.set_caught(True)
                                villain_name = self.world_mgr.current_world.villain_name.upper()
                                self.score_mgr.trigger_game_over(reason=f"CRASHED INTO OBSTACLE ({villain_name})!")
                                self.input_mgr.set_state(GameState.GAME_OVER)
                                self.audio.play("game_over")

                    # Collision: Collectibles
                    collected_items = self.collision_sys.check_player_collectibles(
                        self.player, self.spawner.collectibles
                    )
                    if collected_items:
                        for _ in collected_items:
                            coin_val = 150 if (active_w and active_w_type == "apple_surge") else 50
                            self.score_mgr.add_collectible(value=coin_val)
                            self.chase_mgr.on_collectible()
                            self.world_mgr.coins_in_current_world += 1
                        self.player.animation.trigger_collectible_reaction()
                        self.audio.play("coin")

                    # Collision: Power-Ups
                    collected_powerups = self.collision_sys.check_player_powerups(
                        self.player, self.spawner.powerups
                    )
                    for p in collected_powerups:
                        if p.powerup_type == PowerUpType.EXTRA_LIFE:
                            self.lives += 1
                            self.player.animation.trigger_powerup_activation()
                            self.audio.play("powerup")
                            self.warning_banner_timer = 2.0
                            self.warning_banner_msg = f"+1 EXTRA HEART LIFE! ({self.lives} LIVES)"
                            self.warning_banner_color = (255, 70, 115, 255)
                            continue
                        active = self.powerup_mgr.activate(
                            p.powerup_type,
                            world_index=self.world_mgr.current_index,
                            world_config=self.world_mgr.current_world
                        )
                        self.player.animation.trigger_powerup_activation()
                        self.audio.play("powerup")
                        if p.powerup_type == PowerUpType.DOUBLE_SCORE:
                            self.score_mgr.set_multiplier(2.0)
                        elif p.powerup_type == PowerUpType.WORLD_ABILITY:
                            ab_k = getattr(self.world_mgr.current_world, "ability_type", "")
                            if ab_k == "ocean_surge":
                                self.score_mgr.set_multiplier(2.0)
                            elif ab_k == "sun_radiance":
                                self.chase_mgr.push_back(3.0)

                # =============================================================
                # STATE: NON-PLAYING (Menus / Previews / Paused updates)
                # =============================================================
                else:
                    # In Main Menu or Character Select, animate idle and gentle track drift
                    if current_state in (GameState.MAIN_MENU, GameState.CHARACTER_SELECT):
                        self.track.speed = 8.0
                        self.track.update(dt)
                        self.player.animation.set_idle(True)
                        self.player.animation.update(dt, state="idle", lateral_velocity=0.0)

                # -------------------------------------------------------------
                # Camera Tracking
                # -------------------------------------------------------------
                if current_state == GameState.PLAYING:
                    self.camera.follow(self.player.position, dt)
                elif current_state == GameState.CHARACTER_SELECT:
                    # Showcase camera framing character
                    preview_pos = np.array([0.0, 0.5, 0.0], dtype=np.float32)
                    self.camera.follow(preview_pos, dt)

                # -------------------------------------------------------------
                # Environment Lighting & Sky Atmosphere
                # -------------------------------------------------------------
                if self.transition.is_active:
                    sky_c = self.transition.get_blended_sky()
                else:
                    curr_w = self.world_mgr.current_world
                    sky_c = curr_w.sky_color

                self.renderer.set_clear_color(*sky_c)
                self.renderer.clear()

                # -------------------------------------------------------------
                # 3D Rendering Passes
                # -------------------------------------------------------------
                # Pass A: 3D Environment Track
                self.track.render(self.renderer, self.shader, self.camera)

                # Pass B: 3D Obstacles & Collectibles
                if current_state in (GameState.PLAYING, GameState.PAUSED, GameState.GAME_OVER, GameState.VICTORY):
                    self.spawner.render(self.renderer, self.shader, self.camera)

                # Pass C: 3D Animated Player Character
                self.player.render(self.renderer, self.shader, self.camera)

                # Pass D: 3D Animated Villain Character
                if current_state in (GameState.PLAYING, GameState.PAUSED, GameState.GAME_OVER, GameState.VICTORY):
                    self.villain.render(self.renderer, self.shader, self.camera)

                # -------------------------------------------------------------
                # 2D Screen Overlays & Heads-Up Display
                # -------------------------------------------------------------
                if current_state == GameState.PLAYING:
                    self.hud.render_hud(
                        self.score_mgr,
                        world_mgr=self.world_mgr,
                        transition=self.transition,
                        spawner=self.spawner,
                        chase_mgr=self.chase_mgr,
                        powerup_mgr=self.powerup_mgr,
                        show_debug=self.show_debug,
                        lives=self.lives,
                        warning_msg=self.warning_banner_msg if self.warning_banner_timer > 0.0 else "",
                        warning_color=self.warning_banner_color
                    )
                elif current_state == GameState.MAIN_MENU:
                    self.hud.render_main_menu(self.menu_selected_idx, elapsed_total)
                elif current_state == GameState.CHARACTER_SELECT:
                    self.hud.render_character_select(self.char_select_idx, WORLDS, elapsed_total)
                elif current_state == GameState.PAUSED:
                    self.hud.render_pause_menu(self.pause_selected_idx)
                elif current_state == GameState.GAME_OVER:
                    self.hud.render_game_over(self.score_mgr, self.world_mgr.current_world, self.score_mgr.game_over_reason)
                elif current_state == GameState.VICTORY:
                    self.hud.render_victory(self.score_mgr, elapsed_total)
                elif current_state == GameState.HOW_TO_PLAY:
                    self.hud.render_how_to_play()
                elif current_state == GameState.SETTINGS:
                    self.hud.render_settings(self.audio)

                # -------------------------------------------------------------
                # Swap Buffers & Poll Events
                # -------------------------------------------------------------
                self.window.swap_buffers()
                self.window.poll_events()

                if self.args.frames is not None and frame_count >= self.args.frames:
                    print(f"Reached automated test limit of {frame_count} frames. Exiting cleanly.")
                    break
                if self.args.duration is not None and elapsed_total >= self.args.duration:
                    print(f"Reached automated test duration of {elapsed_total:.2f} seconds. Exiting cleanly.")
                    break

        except Exception as e:
            print(f"Fatal error during execution: {e}", file=sys.stderr)
            import traceback
            traceback.print_exc()
            return 1

        finally:
            self.cleanup()

        return 0

    def cleanup(self) -> None:
        print("Cleaning up GPU resources and shutting down...")
        if self.villain is not None:
            self.villain.delete()
        if self.player is not None:
            self.player.delete()
        if self.track is not None:
            self.track.delete()
        if self.hud is not None:
            self.hud.delete()
        ObstacleMeshCache.get().delete()
        CollectibleMeshCache.get().delete()
        PowerUpMeshCache.get().delete()
        if self.shader is not None:
            self.shader.delete()
        if self.window is not None:
            self.window.close()
        print("Clean shutdown complete.")


def main() -> int:
    args = parse_arguments()
    app = GameApp(args)
    return app.run()


if __name__ == "__main__":
    sys.exit(main())
