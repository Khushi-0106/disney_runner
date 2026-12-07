"""
hud.py - Modern 2D Heads-Up Display (HUD) and Multi-Screen UI Renderer.
Renders Disney-themed UI overlays directly to an OpenGL orthographic quad:
 1. Gameplay HUD (Score, Coins, Distance, World Timer, Pursuit Meter, Power-Ups, F3 Debug)
 2. Main Menu (Play, Character Select, How to Play, Settings, Exit)
 3. Character Selection Carousel (All 8 Disney Heroes, Villains, Abilities, Previews)
 4. Pause Menu (Resume, Restart, Main Menu, Mute Toggle)
 5. Game Over Screen (Catch reason, Stats, High Score, Retry)
 6. Victory Screen (Congratulatory Fanfare, Final Summary, Replay)
 7. How to Play & Settings Overlays
"""

import math
import time
import ctypes
from typing import Tuple, Optional, List, Any
import numpy as np
from PIL import Image, ImageDraw, ImageFont
from OpenGL.GL import (
    glGenTextures, glBindTexture, glTexImage2D, glTexParameteri,
    glTexSubImage2D, glDeleteTextures, glActiveTexture,
    glGenVertexArrays, glBindVertexArray, glDeleteVertexArrays,
    glGenBuffers, glBindBuffer, glBufferData, glDeleteBuffers,
    glEnableVertexAttribArray, glVertexAttribPointer,
    glDrawElements, glEnable, glDisable, glBlendFunc,
    GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE,
    GL_LINEAR, GL_CLAMP_TO_EDGE, GL_TEXTURE_MIN_FILTER, GL_TEXTURE_MAG_FILTER,
    GL_TEXTURE_WRAP_S, GL_TEXTURE_WRAP_T,
    GL_ARRAY_BUFFER, GL_ELEMENT_ARRAY_BUFFER, GL_STATIC_DRAW,
    GL_FLOAT, GL_UNSIGNED_INT, GL_TRIANGLES,
    GL_BLEND, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_DEPTH_TEST
)
from config import settings
from engine.shader import ShaderProgram
from systems.scoring import ScoreManager


class HUD:
    """Modern 2D HUD and Multi-Screen UI Renderer using Dynamic GPU Textures."""

    def __init__(self, width: int = settings.WINDOW_WIDTH, height: int = settings.WINDOW_HEIGHT):
        self.width = width
        self.height = height

        # Load Crisp Typography
        try:
            self.font_logo = ImageFont.truetype("arialbd.ttf", 52)
            self.font_title = ImageFont.truetype("arialbd.ttf", 40)
            self.font_banner = ImageFont.truetype("arialbd.ttf", 32)
            self.font_header = ImageFont.truetype("arialbd.ttf", 22)
            self.font_body = ImageFont.truetype("arialbd.ttf", 17)
            self.font_small = ImageFont.truetype("arial.ttf", 13)
        except Exception:
            try:
                self.font_logo = ImageFont.truetype("arial.ttf", 48)
                self.font_title = ImageFont.truetype("arial.ttf", 38)
                self.font_banner = ImageFont.truetype("arial.ttf", 30)
                self.font_header = ImageFont.truetype("arial.ttf", 20)
                self.font_body = ImageFont.truetype("arial.ttf", 16)
                self.font_small = ImageFont.truetype("arial.ttf", 12)
            except Exception:
                self.font_logo = ImageFont.load_default()
                self.font_title = ImageFont.load_default()
                self.font_banner = ImageFont.load_default()
                self.font_header = ImageFont.load_default()
                self.font_body = ImageFont.load_default()
                self.font_small = ImageFont.load_default()

        # Compile Screen-space Shader
        vert_path = settings.SHADERS_DIR / "hud_vertex.glsl"
        frag_path = settings.SHADERS_DIR / "hud_fragment.glsl"
        self.shader = ShaderProgram(vert_path, frag_path)

        # Full-Screen Orthographic Quad (NDC coordinates)
        quad_vertices = np.array([
            -1.0, -1.0,   0.0, 1.0,
             1.0, -1.0,   1.0, 1.0,
             1.0,  1.0,   1.0, 0.0,
            -1.0,  1.0,   0.0, 0.0,
        ], dtype=np.float32)

        quad_indices = np.array([
            0, 1, 2,
            2, 3, 0
        ], dtype=np.uint32)

        self.vao = glGenVertexArrays(1)
        self.vbo = glGenBuffers(1)
        self.ebo = glGenBuffers(1)

        glBindVertexArray(self.vao)

        glBindBuffer(GL_ARRAY_BUFFER, self.vbo)
        glBufferData(GL_ARRAY_BUFFER, quad_vertices.nbytes, quad_vertices, GL_STATIC_DRAW)

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, self.ebo)
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, quad_indices.nbytes, quad_indices, GL_STATIC_DRAW)

        stride = 4 * ctypes.sizeof(ctypes.c_float)
        glEnableVertexAttribArray(0)
        glVertexAttribPointer(0, 2, GL_FLOAT, False, stride, ctypes.c_void_p(0))
        glEnableVertexAttribArray(1)
        glVertexAttribPointer(1, 2, GL_FLOAT, False, stride, ctypes.c_void_p(2 * ctypes.sizeof(ctypes.c_float)))

        glBindVertexArray(0)

        # Dynamic Texture Setup
        self.texture_id = glGenTextures(1)
        glBindTexture(GL_TEXTURE_2D, self.texture_id)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE)

        # Allocate backing RGBA image
        self.img = Image.new("RGBA", (self.width, self.height), (0, 0, 0, 0))
        self.draw = ImageDraw.Draw(self.img)

        # Upload initial empty buffer
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, self.width, self.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, self.img.tobytes())
        glBindTexture(GL_TEXTURE_2D, 0)

    def on_resize(self, width: int, height: int) -> None:
        self.width = max(1, width)
        self.height = max(1, height)
        self.img = Image.new("RGBA", (self.width, self.height), (0, 0, 0, 0))
        self.draw = ImageDraw.Draw(self.img)
        glBindTexture(GL_TEXTURE_2D, self.texture_id)
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, self.width, self.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, self.img.tobytes())
        glBindTexture(GL_TEXTURE_2D, 0)

    def clear(self) -> None:
        """Clears drawing canvas with transparent alpha."""
        self.img.paste((0, 0, 0, 0), [0, 0, self.width, self.height])

    # -------------------------------------------------------------------------
    # Helper Drawing Primitives
    # -------------------------------------------------------------------------

    def _draw_pill_badge(
        self,
        box: List[int],
        fill_color: Tuple[int, int, int, int],
        border_color: Tuple[int, int, int, int],
        radius: int = 12
    ) -> None:
        x0, y0, x1, y1 = box
        # Drop shadow
        self.draw.rounded_rectangle([x0 + 3, y0 + 3, x1 + 3, y1 + 3], radius=radius, fill=(0, 0, 0, 100))
        self.draw.rounded_rectangle([x0, y0, x1, y1], radius=radius, fill=fill_color, outline=border_color, width=2)

    def _draw_button(
        self,
        box: List[int],
        text: str,
        is_selected: bool,
        accent: Tuple[int, int, int] = (255, 220, 80)
    ) -> None:
        x0, y0, x1, y1 = box
        cx = (x0 + x1) // 2
        cy = (y0 + y1) // 2

        if is_selected:
            fill_c = (35, 45, 75, 240)
            border_c = (*accent, 255)
            text_c = (255, 240, 130, 255)
            # Outer glow
            self.draw.rounded_rectangle([x0 - 3, y0 - 3, x1 + 3, y1 + 3], radius=14, outline=(*accent, 140), width=2)
        else:
            fill_c = (16, 20, 32, 210)
            border_c = (70, 85, 120, 200)
            text_c = (200, 215, 235, 240)

        self._draw_pill_badge(box, fill_color=fill_c, border_color=border_c, radius=12)

        # Center text alignment approximation
        approx_w = len(text) * 11
        self.draw.text((cx - approx_w // 2, cy - 10), text, fill=text_c, font=self.font_header)

    # -------------------------------------------------------------------------
    # 1. Active Gameplay HUD
    # -------------------------------------------------------------------------

    def render_hud(
        self,
        score_mgr: ScoreManager,
        world_mgr=None,
        transition=None,
        spawner=None,
        chase_mgr=None,
        powerup_mgr=None,
        show_debug: bool = False,
        lives: int = 0,
        warning_msg: str = "",
        warning_color=(255, 200, 50, 255)
    ) -> None:
        now = time.time()
        if (now - getattr(self, "_last_hud_upload", 0.0)) < 0.030 and getattr(self, "_has_rendered_once", False):
            self._flush_and_render(upload_texture=False)
            return

        self._last_hud_upload = now
        self._has_rendered_once = True

        self.clear()
        center_x = self.width // 2

        curr_world = world_mgr.current_world if world_mgr is not None else None
        accent_color = curr_world.hud_accent if curr_world is not None else (65, 140, 240)
        collectible_name = curr_world.collectible_name if curr_world is not None else "Coins"

        # -------------------------------------------------------------
        # Badge 1: Collectibles Counter & Item Name (Top Left)
        # -------------------------------------------------------------
        coin_box = [25, 20, 245, 70]
        self._draw_pill_badge(coin_box, fill_color=(15, 18, 30, 220), border_color=(*accent_color, 255))
        self.draw.ellipse([36, 28, 64, 56], fill=(*accent_color, 255), outline=(255, 255, 255, 255), width=2)
        self.draw.text((75, 28), f"{score_mgr.collectibles_count}", fill=(0, 0, 0, 180), font=self.font_header)
        self.draw.text((73, 26), f"{score_mgr.collectibles_count}", fill=(255, 255, 255, 255), font=self.font_header)
        world_coins = getattr(world_mgr, "coins_in_current_world", 0) if world_mgr is not None else 0
        coin_subtext = f"{collectible_name.upper()}: {world_coins}/200"
        self.draw.text((73, 50), coin_subtext, fill=(210, 225, 250, 230), font=self.font_small)

        # -------------------------------------------------------------
        # Badge 1b: Heart Extra Lives (Top Left below Coin Badge)
        # -------------------------------------------------------------
        life_box = [25, 78, 245, 110]
        self._draw_pill_badge(life_box, fill_color=(15, 18, 30, 220), border_color=(255, 80, 115, 230), radius=10)
        self.draw.text((38, 86), f"LIVES: {lives}", fill=(255, 175, 195, 255), font=self.font_small)
        shown = min(lives, 5)
        if shown == 0:
            hx, hy = 122, 87
            self.draw.ellipse([hx, hy, hx + 8, hy + 8], outline=(255, 90, 120, 180), width=1)
            self.draw.ellipse([hx + 6, hy, hx + 14, hy + 8], outline=(255, 90, 120, 180), width=1)
            self.draw.polygon([(hx, hy + 5), (hx + 14, hy + 5), (hx + 7, hy + 14)], outline=(255, 90, 120, 180))
        for i in range(shown):
            hx = 122 + i * 22
            hy = 87
            self.draw.ellipse([hx, hy, hx + 8, hy + 8], fill=(255, 45, 85, 255))
            self.draw.ellipse([hx + 6, hy, hx + 14, hy + 8], fill=(255, 45, 85, 255))
            self.draw.polygon([(hx, hy + 5), (hx + 14, hy + 5), (hx + 7, hy + 14)], fill=(255, 45, 85, 255))

        # -------------------------------------------------------------
        # Power-Up Duration Bar (Below Lives Badge on Left)
        # -------------------------------------------------------------
        if powerup_mgr is not None and not score_mgr.is_game_over:
            if hasattr(powerup_mgr, "get_active_display_list"):
                active_list = powerup_mgr.get_active_display_list()
            elif hasattr(powerup_mgr, "get_active_summary"):
                active_list = powerup_mgr.get_active_summary()
            else:
                active_list = []
            p_y0 = 118
            for item in active_list:
                pw, ph = 240, 36
                p_box = [25, p_y0, 25 + pw, p_y0 + ph]
                b_color = (255, 80, 80, 255) if item["is_critical"] else (*item["color"], 230)
                self._draw_pill_badge(p_box, fill_color=(16, 20, 32, 225), border_color=b_color, radius=8)
                self.draw.ellipse([32, p_y0 + 7, 52, p_y0 + 27], fill=(*item["color"], 255), outline=(255, 255, 255, 255), width=1)
                p_txt = f"{item['name'].upper()}: {item['time_left']:.1f}s"
                txt_color = (255, 90, 90, 255) if item["is_critical"] else (240, 245, 255, 255)
                self.draw.text((58, p_y0 + 9), p_txt, fill=txt_color, font=self.font_small)

                bar_w = 200
                fill_w = max(2, int(bar_w * item["ratio"]))
                self.draw.rounded_rectangle([32, p_y0 + 29, 32 + bar_w, p_y0 + 32], radius=2, fill=(35, 42, 58, 255))
                self.draw.rounded_rectangle([32, p_y0 + 29, 32 + fill_w, p_y0 + 32], radius=2, fill=(*item["color"], 255))
                p_y0 += 42

        # -------------------------------------------------------------
        # Badge 2: World Info & Timer Progress (Top Center)
        # -------------------------------------------------------------
        w_box = [center_x - 225, 20, center_x + 225, 70]
        self._draw_pill_badge(w_box, fill_color=(14, 18, 28, 225), border_color=(*accent_color, 255))
        world_title = f"WORLD {curr_world.index + 1}: {curr_world.name.upper()}" if curr_world else "DISNEY RUNNER"
        self.draw.text((center_x - 204, 27), world_title, fill=(0, 0, 0, 160), font=self.font_header)
        self.draw.text((center_x - 205, 25), world_title, fill=(255, 255, 255, 255), font=self.font_header)
        if world_mgr is not None:
            time_str = f"{int(world_mgr.world_time_remaining)}s"
            self.draw.text((center_x + 172, 26), time_str, fill=(255, 225, 100, 255), font=self.font_body)
            bar_w, bar_h = 410, 7
            bar_x = center_x - 205
            bar_y = 54
            self.draw.rounded_rectangle([bar_x, bar_y, bar_x + bar_w, bar_y + bar_h], radius=3, fill=(30, 36, 50, 255))
            fill_w = max(2, int(bar_w * (1.0 - world_mgr.world_progress)))
            self.draw.rounded_rectangle([bar_x, bar_y, bar_x + fill_w, bar_y + bar_h], radius=3, fill=(*accent_color, 255))

        # -------------------------------------------------------------
        # Badge 3: Score & Distance (Top Right)
        # -------------------------------------------------------------
        score_box = [self.width - 275, 20, self.width - 25, 70]
        self._draw_pill_badge(score_box, fill_color=(15, 18, 30, 220), border_color=(90, 210, 110, 255))
        score_str = f"SCORE: {score_mgr.score:06d}"
        dist_str = f"DIST: {int(score_mgr.distance)}m"
        self.draw.text((self.width - 258, 27), score_str, fill=(0, 0, 0, 160), font=self.font_header)
        self.draw.text((self.width - 260, 25), score_str, fill=(255, 255, 255, 255), font=self.font_header)
        self.draw.text((self.width - 260, 49), dist_str, fill=(130, 225, 255, 255), font=self.font_small)

        # -------------------------------------------------------------
        # Pursuit Proximity Meter (Centered below World Badge)
        # -------------------------------------------------------------
        if chase_mgr is not None and not score_mgr.is_game_over:
            c_state = chase_mgr.state
            prox_ratio = chase_mgr.proximity_ratio
            dist_val = chase_mgr.current_distance
            villain_name = curr_world.villain_name.upper() if curr_world else "PURSUIT"
            if c_state == "safe":
                meter_border = (60, 220, 100, 240)
                meter_bar_fill = (50, 220, 80, 255)
                state_label = f"{villain_name}: SAFE"
                label_color = (120, 255, 150, 255)
            elif c_state == "warning":
                meter_border = (255, 205, 30, 240)
                meter_bar_fill = (255, 195, 25, 255)
                state_label = f"{villain_name}: CLOSE!"
                label_color = (255, 225, 70, 255)
            else:
                meter_border = (255, 50, 50, 255)
                meter_bar_fill = (255, 45, 45, 255)
                state_label = f"{villain_name}: CRITICAL!"
                label_color = (255, 70, 70, 255)

            mw, mh = 430, 34
            m_box = [center_x - mw // 2, 78, center_x + mw // 2, 78 + mh]
            self._draw_pill_badge(m_box, fill_color=(14, 18, 28, 220), border_color=meter_border, radius=10)
            self.draw.text((center_x - 200, 85), state_label, fill=label_color, font=self.font_small)

            bar_x0 = center_x + 40
            bar_y0 = 87
            bar_w = 120
            bar_h = 13
            self.draw.rounded_rectangle([bar_x0, bar_y0, bar_x0 + bar_w, bar_y0 + bar_h], radius=4, fill=(30, 36, 50, 255))
            fill_w = max(4, int(bar_w * prox_ratio))
            self.draw.rounded_rectangle([bar_x0, bar_y0, bar_x0 + fill_w, bar_y0 + bar_h], radius=4, fill=meter_bar_fill)
            self.draw.text((bar_x0 + bar_w + 14, 85), f"{dist_val:.1f}m", fill=(225, 230, 240, 255), font=self.font_small)

        # -------------------------------------------------------------
        # Proactive Upcoming Obstacle Early Warning Alert Badge
        # -------------------------------------------------------------
        if spawner is not None and not score_mgr.is_game_over:
            from entities.obstacle import ObstacleType
            upcoming = [o for o in spawner.obstacles if -28.0 <= o.z <= -3.0 and not o.has_collided]
            if upcoming:
                closest = max(upcoming, key=lambda o: o.z)
                dist_ahead = abs(closest.z)
                obs_t = closest.obstacle_type

                alert_y = self.height // 2 - 140
                if obs_t == ObstacleType.GROUND_BARRIER:
                    badge_color = (255, 195, 20, 255)
                    badge_border = (255, 235, 110, 255)
                    action_text = f"[ JUMP! ]  {dist_ahead:.0f}M"
                    sub_text = "HURDLE AHEAD • PRESS [W] / [SPACE]"
                elif obs_t == ObstacleType.OVERHEAD_BARRIER:
                    badge_color = (40, 180, 255, 255)
                    badge_border = (140, 230, 255, 255)
                    action_text = f"[ SLIDE! ]  {dist_ahead:.0f}M"
                    sub_text = "OVERHEAD BARRIER • PRESS [S] / [DOWN]"
                else:
                    badge_color = (255, 60, 60, 255)
                    badge_border = (255, 140, 140, 255)
                    action_text = f"[ DODGE! ]  {dist_ahead:.0f}M"
                    sub_text = "FULL BLOCKER • CHANGE LANES [A] / [D]"

                bw, bh = 440, 66
                bx0 = center_x - bw // 2
                bx1 = center_x + bw // 2
                self.draw.rounded_rectangle([bx0 + 4, alert_y + 4, bx1 + 4, alert_y + bh + 4], radius=14, fill=(0, 0, 0, 160))
                self.draw.rounded_rectangle([bx0, alert_y, bx1, alert_y + bh], radius=14, fill=(15, 18, 30, 240), outline=badge_border, width=3)

                self.draw.text((center_x - 110, alert_y + 9), action_text, fill=(0, 0, 0, 190), font=self.font_header)
                self.draw.text((center_x - 112, alert_y + 8), action_text, fill=badge_color, font=self.font_header)
                self.draw.text((center_x - 170, alert_y + 39), sub_text, fill=(225, 235, 250, 240), font=self.font_small)

        # Graze Warning / Extra Heart Life Banner
        if warning_msg:
            wb_w, wb_h = 520, 40
            wx0 = center_x - wb_w // 2
            wy0 = 198
            self.draw.rounded_rectangle([wx0, wy0, wx0 + wb_w, wy0 + wb_h], radius=10,
                                        fill=(18, 12, 24, 238), outline=warning_color, width=2)
            self.draw.text((center_x - 190, wy0 + 10), warning_msg, fill=warning_color, font=self.font_body)

        # -------------------------------------------------------------
        # Disney Story Lore & Objective Banner (Bottom Center)
        # -------------------------------------------------------------
        if curr_world is not None and not score_mgr.is_game_over:
            quote = getattr(curr_world, "movie_quote", "")
            if quote:
                qy = self.height - 38
                self.draw.text((center_x - 228, qy + 1), f"“{quote}”", fill=(0, 0, 0, 160), font=self.font_small)
                self.draw.text((center_x - 230, qy), f"“{quote}”", fill=(255, 235, 140, 230), font=self.font_small)

        # -------------------------------------------------------------
        # World Transition Banner
        # -------------------------------------------------------------
        if transition is not None and transition.show_banner and transition.banner_alpha > 0.01:
            alpha = int(transition.banner_alpha * 240)
            banner_w, banner_h = 700, 115
            by0 = self.height // 3
            by1 = by0 + banner_h
            bx0 = center_x - banner_w // 2
            bx1 = center_x + banner_w // 2
            to_w = transition.to_world
            border_c = (*to_w.hud_accent, alpha) if to_w else (255, 220, 80, alpha)

            self.draw.rounded_rectangle([bx0 + 5, by0 + 5, bx1 + 5, by1 + 5], radius=18, fill=(0, 0, 0, int(alpha * 0.5)))
            self.draw.rounded_rectangle([bx0, by0, bx1, by1], radius=18, fill=(10, 14, 24, alpha), outline=border_c, width=3)

            title_text = f"WELCOME TO {transition.title_text}!"
            self.draw.text((center_x - 288, by0 + 20), title_text, fill=(0, 0, 0, int(transition.banner_alpha * 180)), font=self.font_banner)
            self.draw.text((center_x - 290, by0 + 18), title_text, fill=(255, 240, 120, int(transition.banner_alpha * 255)), font=self.font_banner)
            self.draw.text((center_x - 228, by0 + 72), transition.subtitle_text, fill=(0, 0, 0, int(transition.banner_alpha * 180)), font=self.font_body)
            self.draw.text((center_x - 230, by0 + 70), transition.subtitle_text, fill=(200, 225, 255, int(transition.banner_alpha * 255)), font=self.font_body)

        # Screen Flash
        if transition is not None and transition.screen_flash_alpha > 0.01:
            flash_a = int(transition.screen_flash_alpha * 255)
            self.draw.rectangle([0, 0, self.width, self.height], fill=(255, 255, 255, flash_a))

        # -------------------------------------------------------------
        # Debug Overlay (Bottom-Left)
        # -------------------------------------------------------------
        if show_debug and spawner is not None:
            stats = spawner.get_debug_stats()
            chase_stats = chase_mgr.get_debug_stats() if chase_mgr is not None else {}
            w_stats = world_mgr.get_debug_stats() if world_mgr is not None else {}
            dbg_lines = [
                f"[SYSTEM DEBUG] (F3 to hide)",
                f"Active World:     {w_stats.get('world_name', 'N/A')} ({w_stats.get('world_index', 0)+1}/8)",
                f"World Timer:      {w_stats.get('world_timer', 0.0):.1f}s / {w_stats.get('world_duration', 60.0):.1f}s",
                f"Transitions:      {w_stats.get('total_transitions', 0)}",
                f"Waves Spawned:    {stats['waves_spawned']}",
                f"Active Hazards:   {stats['active_obstacles']} obs, {stats['active_collectibles']} items",
                f"Villain Pursuit:  {chase_stats.get('chase_distance', 0.0):.2f}m ({chase_stats.get('state', 'N/A')})"
            ]
            dbg_w, dbg_h = 320, 20 + len(dbg_lines) * 20
            dbg_y0 = self.height - dbg_h - 20
            self._draw_pill_badge([20, dbg_y0, 20 + dbg_w, dbg_y0 + dbg_h], fill_color=(12, 16, 26, 225), border_color=(100, 180, 255, 200), radius=8)
            for idx, line in enumerate(dbg_lines):
                c = (255, 220, 60, 255) if idx == 0 else (220, 230, 245, 255)
                self.draw.text((30, dbg_y0 + 8 + idx * 20), line, fill=c, font=self.font_small)

        self._flush_and_render()

    # Backwards compatibility alias for regression tests
    update_and_render = render_hud

    # -------------------------------------------------------------------------
    # 2. Main Menu Screen
    # -------------------------------------------------------------------------

    def render_main_menu(self, selected_index: int, anim_time: float) -> None:
        self.clear()
        center_x = self.width // 2

        # Translucent dark fantasy backdrop
        self.draw.rectangle([0, 0, self.width, self.height], fill=(10, 14, 25, 215))

        # Animated sparkling fairy stars
        for i in range(24):
            sx = int((math.sin(anim_time * 0.8 + i * 2.3) * 0.5 + 0.5) * self.width)
            sy = int((math.cos(anim_time * 0.6 + i * 1.7) * 0.5 + 0.5) * self.height)
            s_alpha = int((math.sin(anim_time * 2.5 + i) * 0.5 + 0.5) * 220)
            self.draw.ellipse([sx - 2, sy - 2, sx + 2, sy + 2], fill=(255, 245, 180, s_alpha))

        # Title Emblem Box
        tw, th = 780, 130
        ty0 = 70
        t_box = [center_x - tw // 2, ty0, center_x + tw // 2, ty0 + th]
        self._draw_pill_badge(t_box, fill_color=(18, 24, 42, 245), border_color=(255, 225, 80, 255), radius=20)

        # Title Glow & Typography
        title = "DISNEY: RUN THROUGH THE STORIES"
        self.draw.text((center_x - 365, ty0 + 22), title, fill=(0, 0, 0, 180), font=self.font_title)
        self.draw.text((center_x - 367, ty0 + 20), title, fill=(255, 235, 110, 255), font=self.font_title)

        subtitle = "An Endless 3D Disney Adventure Across Eight Magical Worlds"
        self.draw.text((center_x - 240, ty0 + 78), subtitle, fill=(180, 220, 255, 240), font=self.font_body)

        # Menu Buttons
        options = ["PLAY GAME", "CHARACTER SELECT", "HOW TO PLAY", "SETTINGS", "EXIT"]
        bw, bh = 340, 50
        by_start = 240
        for idx, opt in enumerate(options):
            b_box = [center_x - bw // 2, by_start + idx * 64, center_x + bw // 2, by_start + idx * 64 + bh]
            self._draw_button(b_box, opt, is_selected=(idx == selected_index))

        # Footer Navigation Prompt
        prompt = "[UP / DOWN] Navigate   |   [ENTER / SPACE] Select   |   [ESC] Exit"
        self.draw.text((center_x - 225, self.height - 45), prompt, fill=(180, 195, 225, 220), font=self.font_small)

        self._flush_and_render()

    # -------------------------------------------------------------------------
    # 3. Character Selection Screen
    # -------------------------------------------------------------------------

    def render_character_select(self, selected_index: int, worlds: list, anim_time: float) -> None:
        self.clear()
        center_x = self.width // 2

        self.draw.rectangle([0, 0, self.width, self.height], fill=(12, 16, 28, 220))

        # Header Badge
        h_box = [center_x - 280, 25, center_x + 280, 85]
        self._draw_pill_badge(h_box, fill_color=(20, 26, 46, 240), border_color=(255, 220, 80, 255), radius=16)
        title = "SELECT YOUR DISNEY RUNNER"
        self.draw.text((center_x - 210, 38), title, fill=(255, 240, 120, 255), font=self.font_title)

        world = worlds[selected_index % len(worlds)]
        accent = world.hud_accent

        # Main Character Profile Card (Center)
        cw, ch = 680, 360
        cy0 = 120
        c_box = [center_x - cw // 2, cy0, center_x + cw // 2, cy0 + ch]
        self._draw_pill_badge(c_box, fill_color=(18, 24, 40, 245), border_color=(*accent, 255), radius=18)

        # Runner & Villain Showcase
        r_name = world.runner_name.upper()
        v_name = world.villain_name.upper()
        w_title = f"WORLD {world.index + 1}: {world.name.upper()}"

        # Card Title
        self.draw.text((center_x - 300, cy0 + 25), r_name, fill=(255, 255, 255, 255), font=self.font_title)
        self.draw.text((center_x + 100, cy0 + 35), f"vs. {v_name}", fill=(255, 110, 110, 255), font=self.font_header)

        # Separator line
        self.draw.line([center_x - 300, cy0 + 80, center_x + 300, cy0 + 80], fill=(*accent, 200), width=2)

        # Profile Data Rows
        y_r = cy0 + 105
        self.draw.text((center_x - 300, y_r), "Running Environment:", fill=(160, 185, 220, 255), font=self.font_header)
        self.draw.text((center_x - 30, y_r), w_title, fill=(255, 235, 120, 255), font=self.font_header)

        y_r += 40
        self.draw.text((center_x - 300, y_r), "Pursuing Antagonist:", fill=(160, 185, 220, 255), font=self.font_header)
        self.draw.text((center_x - 30, y_r), world.villain_name, fill=(255, 140, 140, 255), font=self.font_header)

        y_r += 40
        self.draw.text((center_x - 300, y_r), "Magical Collectible:", fill=(160, 185, 220, 255), font=self.font_header)
        self.draw.text((center_x - 30, y_r), world.collectible_name, fill=(130, 225, 255, 255), font=self.font_header)

        y_r += 40
        self.draw.text((center_x - 300, y_r), "Special Story Ability:", fill=(160, 185, 220, 255), font=self.font_header)
        self.draw.text((center_x - 30, y_r), world.ability_name, fill=(120, 255, 160, 255), font=self.font_header)

        y_r += 40
        desc_box = [center_x - 300, y_r, center_x + 300, y_r + 65]
        self._draw_pill_badge(desc_box, fill_color=(12, 16, 28, 220), border_color=(*accent, 180), radius=10)
        obj_text = getattr(world, "story_objective", world.subtitle)
        self.draw.text((center_x - 285, y_r + 12), f"OBJECTIVE: {obj_text}", fill=(255, 235, 140, 255), font=self.font_small)
        self.draw.text((center_x - 285, y_r + 36), f"LORE: “{getattr(world, 'movie_quote', '')}”", fill=(210, 230, 255, 230), font=self.font_small)

        # Left / Right Arrow Carousel Buttons
        self._draw_button([center_x - cw // 2 - 85, cy0 + ch // 2 - 30, center_x - cw // 2 - 15, cy0 + ch // 2 + 30], "<", False)
        self._draw_button([center_x + cw // 2 + 15, cy0 + ch // 2 - 30, center_x + cw // 2 + 85, cy0 + ch // 2 + 30], ">", False)

        # 8-World Carousel Indicator Dots
        dot_spacing = 30
        dots_x0 = center_x - ((len(worlds) - 1) * dot_spacing) // 2
        for idx in range(len(worlds)):
            dx = dots_x0 + idx * dot_spacing
            dy = cy0 + ch + 30
            if idx == (selected_index % len(worlds)):
                self.draw.ellipse([dx - 7, dy - 7, dx + 7, dy + 7], fill=(*accent, 255), outline=(255, 255, 255, 255), width=2)
            else:
                self.draw.ellipse([dx - 4, dy - 4, dx + 4, dy + 4], fill=(70, 85, 120, 200))

        # Start Run Button
        s_box = [center_x - 170, cy0 + ch + 60, center_x + 170, cy0 + ch + 115]
        self._draw_button(s_box, "[ENTER] START RUN", is_selected=True, accent=accent)

        prompt = "[A / D] or [LEFT / RIGHT] Cycle Character   |   [ENTER] Select   |   [ESC] Back"
        self.draw.text((center_x - 260, self.height - 35), prompt, fill=(180, 195, 225, 220), font=self.font_small)

        self._flush_and_render()

    # -------------------------------------------------------------------------
    # 4. Pause Screen
    # -------------------------------------------------------------------------

    def render_pause_menu(self, selected_index: int) -> None:
        self.clear()
        center_x = self.width // 2

        # Dimmed backdrop
        self.draw.rectangle([0, 0, self.width, self.height], fill=(8, 12, 22, 190))

        pw, ph = 460, 360
        py0 = (self.height // 2) - ph // 2
        p_box = [center_x - pw // 2, py0, center_x + pw // 2, py0 + ph]
        self._draw_pill_badge(p_box, fill_color=(18, 24, 40, 245), border_color=(120, 190, 255, 255), radius=18)

        # Title
        title = "GAME PAUSED"
        self.draw.text((center_x - 142, py0 + 26), title, fill=(0, 0, 0, 160), font=self.font_title)
        self.draw.text((center_x - 144, py0 + 24), title, fill=(255, 235, 120, 255), font=self.font_title)

        options = ["RESUME RUN", "RESTART RUN", "MAIN MENU", "TOGGLE MUTE (M)"]
        bw, bh = 340, 48
        by_start = py0 + 95
        for idx, opt in enumerate(options):
            b_box = [center_x - bw // 2, by_start + idx * 60, center_x + bw // 2, by_start + idx * 60 + bh]
            self._draw_button(b_box, opt, is_selected=(idx == selected_index))

        prompt = "[UP / DOWN] Navigate   |   [ENTER] Select   |   [P / ESC] Resume"
        self.draw.text((center_x - 190, py0 + ph + 20), prompt, fill=(200, 215, 240, 220), font=self.font_small)

        self._flush_and_render()

    # -------------------------------------------------------------------------
    # 5. Game Over Screen
    # -------------------------------------------------------------------------

    def render_game_over(self, score_mgr: ScoreManager, curr_world, reason: str = "") -> None:
        self.clear()
        center_x = self.width // 2

        self.draw.rectangle([0, 0, self.width, self.height], fill=(12, 10, 18, 210))

        cw, ch = 620, 420
        cy0 = (self.height // 2) - ch // 2
        c_box = [center_x - cw // 2, cy0, center_x + cw // 2, cy0 + ch]
        self._draw_pill_badge(c_box, fill_color=(20, 22, 36, 250), border_color=(255, 75, 75, 255), radius=18)

        # Title
        title = "GAME OVER"
        self.draw.text((center_x - 142, cy0 + 24), title, fill=(0, 0, 0, 180), font=self.font_title)
        self.draw.text((center_x - 140, cy0 + 22), title, fill=(255, 80, 80, 255), font=self.font_title)

        v_name = curr_world.villain_name if curr_world else "THE VILLAIN"
        r_txt = reason or f"Caught by {v_name}!"
        self.draw.text((center_x - 200, cy0 + 78), f"Reason: {r_txt}", fill=(255, 200, 80, 255), font=self.font_body)

        # Stats Breakdown
        y_stat = cy0 + 125
        self.draw.text((center_x - 200, y_stat), "Final Score:", fill=(200, 210, 230, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_stat), f"{score_mgr.score}", fill=(255, 230, 60, 255), font=self.font_header)

        y_stat += 38
        self.draw.text((center_x - 200, y_stat), "Distance Run:", fill=(200, 210, 230, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_stat), f"{int(score_mgr.distance)}m", fill=(120, 215, 255, 255), font=self.font_header)

        y_stat += 38
        c_name = curr_world.collectible_name if curr_world else "Treasures"
        self.draw.text((center_x - 200, y_stat), f"{c_name} Picked:", fill=(200, 210, 230, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_stat), f"{score_mgr.collectibles_count}", fill=(255, 210, 40, 255), font=self.font_header)

        y_stat += 38
        w_reached = f"World {curr_world.index + 1}: {curr_world.name}" if curr_world else "N/A"
        self.draw.text((center_x - 200, y_stat), "World Reached:", fill=(200, 210, 230, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_stat), w_reached, fill=(160, 220, 255, 255), font=self.font_header)

        # Action Buttons
        self._draw_button([center_x - 240, cy0 + 325, center_x - 20, cy0 + 385], "[SPACE] RETRY", is_selected=True, accent=(255, 80, 80))
        self._draw_button([center_x + 20, cy0 + 325, center_x + 240, cy0 + 385], "[ESC] MENU", is_selected=False)

        self._flush_and_render()

    # -------------------------------------------------------------------------
    # 6. Victory Screen
    # -------------------------------------------------------------------------

    def render_victory(self, score_mgr: ScoreManager, anim_time: float) -> None:
        self.clear()
        center_x = self.width // 2

        self.draw.rectangle([0, 0, self.width, self.height], fill=(10, 16, 26, 215))

        # Golden confetti / sparkling particle stars
        for i in range(32):
            px = int((math.sin(anim_time * 1.2 + i * 1.9) * 0.5 + 0.5) * self.width)
            py = int((anim_time * 180 + i * 45) % self.height)
            p_color = (255, 225, 80, 230) if i % 2 == 0 else (120, 220, 255, 230)
            self.draw.rectangle([px, py, px + 4, py + 4], fill=p_color)

        cw, ch = 660, 440
        cy0 = (self.height // 2) - ch // 2
        c_box = [center_x - cw // 2, cy0, center_x + cw // 2, cy0 + ch]
        self._draw_pill_badge(c_box, fill_color=(20, 26, 44, 250), border_color=(255, 220, 60, 255), radius=20)

        # Title
        title = "MAGICAL VICTORY!"
        self.draw.text((center_x - 195, cy0 + 26), title, fill=(0, 0, 0, 180), font=self.font_title)
        self.draw.text((center_x - 197, cy0 + 24), title, fill=(255, 235, 90, 255), font=self.font_title)

        sub = "You successfully ran through all 8 Disney Story Worlds!"
        self.draw.text((center_x - 225, cy0 + 82), sub, fill=(180, 230, 255, 255), font=self.font_body)

        y_stat = cy0 + 130
        self.draw.text((center_x - 200, y_stat), "Grand Total Score:", fill=(200, 210, 230, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_stat), f"{score_mgr.score}", fill=(255, 235, 60, 255), font=self.font_header)

        y_stat += 38
        self.draw.text((center_x - 200, y_stat), "Distance Traveled:", fill=(200, 210, 230, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_stat), f"{int(score_mgr.distance)}m", fill=(120, 215, 255, 255), font=self.font_header)

        y_stat += 38
        self.draw.text((center_x - 200, y_stat), "Artifacts Collected:", fill=(200, 210, 230, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_stat), f"{score_mgr.collectibles_count}", fill=(255, 210, 40, 255), font=self.font_header)

        y_stat += 38
        self.draw.text((center_x - 200, y_stat), "Disney Worlds Cleared:", fill=(200, 210, 230, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_stat), "8 / 8 ALL WORLDS!", fill=(120, 255, 160, 255), font=self.font_header)

        self._draw_button([center_x - 240, cy0 + 345, center_x - 20, cy0 + 405], "[ENTER] PLAY AGAIN", is_selected=True)
        self._draw_button([center_x + 20, cy0 + 345, center_x + 240, cy0 + 405], "[ESC] MAIN MENU", is_selected=False)

        self._flush_and_render()

    # -------------------------------------------------------------------------
    # 7. How to Play Screen
    # -------------------------------------------------------------------------

    def render_how_to_play(self) -> None:
        self.clear()
        center_x = self.width // 2

        self.draw.rectangle([0, 0, self.width, self.height], fill=(10, 14, 25, 225))

        bw, bh = 740, 520
        by0 = 80
        b_box = [center_x - bw // 2, by0, center_x + bw // 2, by0 + bh]
        self._draw_pill_badge(b_box, fill_color=(18, 24, 40, 250), border_color=(255, 220, 80, 255), radius=18)

        title = "HOW TO PLAY"
        self.draw.text((center_x - 110, by0 + 20), title, fill=(255, 235, 110, 255), font=self.font_title)

        controls_info = [
            ("[A] / [LEFT ARROW]", "Move Left to Lane -1"),
            ("[D] / [RIGHT ARROW]", "Move Right to Lane +1"),
            ("[W] / [UP] / [SPACE]", "Jump over Ground Hurdles & Barriers"),
            ("[S] / [DOWN ARROW]", "Slide under Overhead High Bars (Fast Drop in air)"),
            ("[P] / [ESC]", "Pause & Resume Gameplay"),
            ("[M]", "Toggle Audio Mute (ON / OFF)"),
            ("[F3]", "Toggle HUD Debug Statistics Overlay"),
        ]

        y_c = by0 + 75
        for key, desc in controls_info:
            self.draw.text((center_x - 300, y_c), key, fill=(255, 220, 100, 255), font=self.font_header)
            self.draw.text((center_x - 20, y_c), desc, fill=(210, 225, 250, 255), font=self.font_header)
            y_c += 35

        # Gameplay Tips
        y_c += 10
        self.draw.line([center_x - 300, y_c, center_x + 300, y_c], fill=(80, 120, 180, 200), width=1)
        y_c += 15

        tips = [
            "• Avoid stumbling! Hitting hurdles lets the pursuing villain catch up.",
            "• Pick up magical story treasures to gain speed and recover chase distance.",
            "• Grab Magic Shields, Magnets, 2X Multipliers, and Celestial World Orbs!",
            "• Every 60 seconds, experience a seamless transition to the next Disney story.",
        ]
        for tip in tips:
            self.draw.text((center_x - 300, y_c), tip, fill=(160, 215, 255, 255), font=self.font_body)
            y_c += 26

        self._draw_button([center_x - 120, by0 + bh - 65, center_x + 120, by0 + bh - 15], "[ESC] BACK", is_selected=True)

        self._flush_and_render()

    # -------------------------------------------------------------------------
    # 8. Settings Screen
    # -------------------------------------------------------------------------

    def render_settings(self, audio_manager) -> None:
        self.clear()
        center_x = self.width // 2

        self.draw.rectangle([0, 0, self.width, self.height], fill=(10, 14, 25, 225))

        bw, bh = 600, 420
        by0 = 120
        b_box = [center_x - bw // 2, by0, center_x + bw // 2, by0 + bh]
        self._draw_pill_badge(b_box, fill_color=(18, 24, 40, 250), border_color=(255, 220, 80, 255), radius=18)

        title = "SETTINGS"
        self.draw.text((center_x - 85, by0 + 24), title, fill=(255, 235, 110, 255), font=self.font_title)

        is_muted = audio_manager.muted if audio_manager else False
        mute_status = "MUTED" if is_muted else "ENABLED"
        mute_color = (255, 90, 90, 255) if is_muted else (120, 255, 140, 255)

        y_s = by0 + 95
        self.draw.text((center_x - 230, y_s), "Sound Effects & Audio:", fill=(200, 215, 240, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_s), mute_status, fill=mute_color, font=self.font_header)

        y_s += 45
        self.draw.text((center_x - 230, y_s), "Mute Shortcut:", fill=(200, 215, 240, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_s), "[M] Key", fill=(255, 220, 100, 255), font=self.font_header)

        y_s += 45
        self.draw.text((center_x - 230, y_s), "Display Resolution:", fill=(200, 215, 240, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_s), f"{self.width}x{self.height} (60 FPS VSync)", fill=(130, 220, 255, 255), font=self.font_header)

        y_s += 45
        self.draw.text((center_x - 230, y_s), "Graphics Driver:", fill=(200, 215, 240, 255), font=self.font_header)
        self.draw.text((center_x + 60, y_s), "OpenGL 3.3 Core Profile", fill=(130, 220, 255, 255), font=self.font_header)

        self._draw_button([center_x - 140, by0 + bh - 75, center_x + 140, by0 + bh - 20], "[ESC] BACK", is_selected=True)

        self._flush_and_render()

    # -------------------------------------------------------------------------
    # Texture Upload & Draw Elements
    # -------------------------------------------------------------------------

    def _flush_and_render(self, upload_texture: bool = True) -> None:
        if upload_texture:
            tex_bytes = self.img.tobytes()
            glActiveTexture(GL_TEXTURE0)
            glBindTexture(GL_TEXTURE_2D, self.texture_id)
            glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, self.width, self.height, GL_RGBA, GL_UNSIGNED_BYTE, tex_bytes)

        glDisable(GL_DEPTH_TEST)
        glEnable(GL_BLEND)
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)

        self.shader.use()
        self.shader.set_int("uTexture", 0)

        glBindVertexArray(self.vao)
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, None)
        glBindVertexArray(0)

        self.shader.unbind()
        glDisable(GL_BLEND)
        glEnable(GL_DEPTH_TEST)

    def delete(self) -> None:
        if self.texture_id:
            glDeleteTextures(1, [self.texture_id])
            self.texture_id = 0
        if self.vbo:
            glDeleteBuffers(1, [self.vbo])
            self.vbo = 0
        if self.ebo:
            glDeleteBuffers(1, [self.ebo])
            self.ebo = 0
        if self.vao:
            glDeleteVertexArrays(1, [self.vao])
            self.vao = 0
        if self.shader:
            self.shader.delete()
            self.shader = None
