"""
window.py - GLFW Window Lifecycle and OpenGL Context Manager.
Encapsulates window creation, resize callbacks, frame delta timing, and input polling.
"""

from typing import Callable, Optional, List
import glfw
from OpenGL.GL import glViewport
from config import settings


class Window:
    """Manages GLFW window lifecycle, context initialization, and input events."""

    def __init__(
        self,
        width: int = settings.WINDOW_WIDTH,
        height: int = settings.WINDOW_HEIGHT,
        title: str = settings.WINDOW_TITLE,
        vsync: bool = settings.VSYNC
    ):
        self.width = width
        self.height = height
        self.title = title
        self.vsync = vsync
        self.window = None

        self._last_frame_time = 0.0
        self.delta_time = 0.0

        # Resize callbacks registry
        self._resize_callbacks: List[Callable[[int, int], None]] = []
        # External key callbacks (do not override with built-in ESC-close)
        self._external_key_callbacks: List[Callable] = []
        # Mouse click callbacks
        self._mouse_button_callbacks: List[Callable] = []

        self._init_glfw()

    def _init_glfw(self) -> None:
        """Initializes GLFW and creates a modern OpenGL 3.3 Core profile window."""
        if not glfw.init():
            raise RuntimeError("Failed to initialize GLFW library.")

        # Request modern OpenGL Core Profile
        glfw.window_hint(glfw.CONTEXT_VERSION_MAJOR, settings.OPENGL_MAJOR_VERSION)
        glfw.window_hint(glfw.CONTEXT_VERSION_MINOR, settings.OPENGL_MINOR_VERSION)
        glfw.window_hint(glfw.OPENGL_PROFILE, glfw.OPENGL_CORE_PROFILE)
        if settings.OPENGL_FORWARD_COMPAT:
            glfw.window_hint(glfw.OPENGL_FORWARD_COMPAT, glfw.TRUE)
        glfw.window_hint(glfw.RESIZABLE, glfw.TRUE)

        # Create window
        self.window = glfw.create_window(self.width, self.height, self.title, None, None)
        if not self.window:
            glfw.terminate()
            raise RuntimeError("Failed to create GLFW window with OpenGL 3.3 Core Profile.")

        glfw.make_context_current(self.window)

        # Set swap interval (VSync)
        glfw.swap_interval(1 if self.vsync else 0)

        # Setup callbacks
        glfw.set_framebuffer_size_callback(self.window, self._framebuffer_size_callback)
        # NOTE: Key callback set here as default; replaced by InputManager in main.py
        glfw.set_key_callback(self.window, self._key_callback_combined)
        glfw.set_mouse_button_callback(self.window, self._mouse_button_callback_combined)

        # Configure initial viewport
        fb_width, fb_height = glfw.get_framebuffer_size(self.window)
        glViewport(0, 0, fb_width, fb_height)

        self._last_frame_time = glfw.get_time()

    def add_resize_callback(self, callback: Callable[[int, int], None]) -> None:
        """Register a callback for window/framebuffer resize events."""
        self._resize_callbacks.append(callback)

    def add_key_callback(self, callback: Callable) -> None:
        """Register an external key callback (e.g. InputManager) without losing ESC-close."""
        self._external_key_callbacks.append(callback)
        # Re-install combined callback so GLFW knows about it
        glfw.set_key_callback(self.window, self._key_callback_combined)

    def add_mouse_button_callback(self, callback: Callable) -> None:
        """Register a mouse button callback."""
        self._mouse_button_callbacks.append(callback)

    def _framebuffer_size_callback(self, window, width: int, height: int) -> None:
        """Internal callback invoked by GLFW when window dimensions change."""
        if width > 0 and height > 0:
            self.width = width
            self.height = height
            glViewport(0, 0, width, height)
            for callback in self._resize_callbacks:
                callback(width, height)

    def _key_callback_combined(self, window, key: int, scancode: int, action: int, mods: int) -> None:
        """Combined key handler: routes to all registered external callbacks first."""
        for cb in self._external_key_callbacks:
            try:
                cb(window, key, scancode, action, mods)
            except Exception as e:
                print(f"[WINDOW] key callback error: {e}")

    def _mouse_button_callback_combined(self, window, button: int, action: int, mods: int) -> None:
        """Routes mouse clicks to all registered mouse button callbacks."""
        for cb in self._mouse_button_callbacks:
            try:
                x, y = glfw.get_cursor_pos(window)
                cb(window, button, action, mods, x, y)
            except Exception as e:
                print(f"[WINDOW] mouse callback error: {e}")

    def update_delta_time(self) -> float:
        """Calculates elapsed time between consecutive frames in seconds."""
        current_time = glfw.get_time()
        self.delta_time = current_time - self._last_frame_time
        self._last_frame_time = current_time
        return self.delta_time

    def should_close(self) -> bool:
        """Checks if the window has been instructed to close."""
        return glfw.window_should_close(self.window)

    def swap_buffers(self) -> None:
        """Swaps front and back buffers."""
        glfw.swap_buffers(self.window)

    def poll_events(self) -> None:
        """Polls for system and input events."""
        glfw.poll_events()

    def get_time(self) -> float:
        """Returns total elapsed time since GLFW init."""
        return glfw.get_time()

    def close(self) -> None:
        """Closes and cleans up GLFW window resources."""
        if self.window:
            glfw.destroy_window(self.window)
            self.window = None
        glfw.terminate()
