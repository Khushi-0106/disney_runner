"""
camera.py - 3D Camera system with View, Perspective Projection, Trauma Screen Shake,
and Cinematic Capture Framing.
"""

import math
import numpy as np
import pyrr
import glfw
from config import settings


class Camera:
    """Manages 3D view and projection matrices using Pyrr with smooth third-person follow,
    dynamic impact trauma shake, and cinematic game-over capture framing."""

    def __init__(
        self,
        position: list[float] | np.ndarray = None,
        target: list[float] | np.ndarray = None,
        up: list[float] | np.ndarray = None,
        fov: float = settings.DEFAULT_FOV,
        aspect_ratio: float = settings.WINDOW_WIDTH / settings.WINDOW_HEIGHT,
        near: float = settings.NEAR_CLIP,
        far: float = settings.FAR_CLIP,
        offset: list[float] | np.ndarray = None,
        smooth_speed: float = settings.CAMERA_SMOOTH_SPEED
    ):
        self.position = np.array(position if position is not None else settings.CAMERA_POS, dtype=np.float32)
        self.target = np.array(target if target is not None else settings.CAMERA_TARGET, dtype=np.float32)
        self.up = np.array(up if up is not None else settings.CAMERA_UP, dtype=np.float32)

        self.offset = np.array(offset if offset is not None else settings.CAMERA_OFFSET, dtype=np.float32)
        self.smooth_speed = smooth_speed

        self.fov = fov
        self.aspect_ratio = aspect_ratio
        self.near = near
        self.far = far

        # Impact Screen Shake Trauma (0.0 to 1.0)
        self.trauma: float = 0.0

        # Cinematic capture framing mode
        self.is_cinematic_capture: bool = False

        self._projection_matrix: pyrr.Matrix44 = None
        self._update_projection()

    def _update_projection(self) -> None:
        """Recalculates the perspective projection matrix."""
        self._projection_matrix = pyrr.Matrix44.perspective_projection(
            self.fov,
            self.aspect_ratio,
            self.near,
            self.far
        )

    def set_aspect_ratio(self, width: int, height: int) -> None:
        """Updates aspect ratio and recalculates projection matrix upon window resize."""
        if height <= 0:
            height = 1
        self.aspect_ratio = float(width) / float(height)
        self._update_projection()

    def add_trauma(self, amount: float) -> None:
        """Adds screen shake trauma on obstacle impact (0.35 small, 0.7 medium, 1.0 crash)."""
        self.trauma = min(1.0, self.trauma + amount)

    def set_cinematic_capture(self, active: bool = True) -> None:
        """Switches to low-angle dramatic side view to showcase the villain catching the player."""
        self.is_cinematic_capture = active

    def follow(self, target_pos: list[float] | np.ndarray, delta_time: float) -> None:
        """
        Smoothly follows target position (player) with exponential damping.
        Transitions to cinematic framing when villain catches player.
        """
        target_pos_arr = np.array(target_pos, dtype=np.float32)

        # Decay impact screen shake trauma
        if self.trauma > 0.0 and delta_time > 0.0:
            self.trauma = max(0.0, self.trauma - 1.6 * delta_time)

        if self.is_cinematic_capture:
            # Cinematic low 3/4 side angle showing both hero and villain during capture
            desired_pos = np.array([
                target_pos_arr[0] + 3.0,
                1.4,
                target_pos_arr[2] + 4.2
            ], dtype=np.float32)
            desired_target = np.array([
                target_pos_arr[0] * 0.5,
                1.1,
                target_pos_arr[2] + 0.8
            ], dtype=np.float32)
            smooth_rate = 6.0
        else:
            # Subtly follow jumping movement without camera disorientation
            subtle_jump_y = target_pos_arr[1] * 0.35
            desired_pos = np.array([
                target_pos_arr[0] + self.offset[0],
                self.offset[1] + subtle_jump_y,
                target_pos_arr[2] + self.offset[2]
            ], dtype=np.float32)

            desired_target = np.array([
                target_pos_arr[0] * 0.4,
                1.2 + (target_pos_arr[1] * 0.20),
                target_pos_arr[2] - settings.CAMERA_LOOK_AHEAD
            ], dtype=np.float32)
            smooth_rate = self.smooth_speed

        if delta_time > 0.0:
            factor = min(1.0, 1.0 - np.exp(-smooth_rate * delta_time))
            self.position += (desired_pos - self.position) * factor
            self.target += (desired_target - self.target) * factor
        else:
            self.position = desired_pos
            self.target = desired_target

    def get_view_matrix(self) -> pyrr.Matrix44:
        """Computes the view matrix with procedural impact trauma screen shake."""
        pos = np.copy(self.position)
        tgt = np.copy(self.target)

        if self.trauma > 0.001:
            shake = self.trauma * self.trauma  # Quadratic trauma response
            t_now = glfw.get_time() if glfw.init() else 0.0
            # Multi-frequency sinusoidal rotational & translational shake
            ox = math.sin(t_now * 38.0) * 0.32 * shake
            oy = math.cos(t_now * 44.0) * 0.24 * shake
            oz = math.sin(t_now * 32.0) * 0.18 * shake
            pos[0] += ox
            pos[1] += oy
            pos[2] += oz
            tgt[0] += ox * 0.5
            tgt[1] += oy * 0.5

        return pyrr.Matrix44.look_at(pos, tgt, self.up)

    def get_projection_matrix(self) -> pyrr.Matrix44:
        """Returns the current perspective projection matrix."""
        return self._projection_matrix
