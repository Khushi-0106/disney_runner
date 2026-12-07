"""
input.py - Centralized Game State Machine and Unified Input Manager.
Handles keyboard & gamepad events with clean debounce, state routing,
and prevention of conflicting or stuck keys.
"""

from enum import Enum
from typing import Callable, Dict, Optional, Set
import glfw


class GameState(str, Enum):
    MAIN_MENU = "main_menu"
    CHARACTER_SELECT = "character_select"
    PLAYING = "playing"
    PAUSED = "paused"
    GAME_OVER = "game_over"
    VICTORY = "victory"
    HOW_TO_PLAY = "how_to_play"
    SETTINGS = "settings"


class InputManager:
    """
    Centralized event dispatcher routing raw GLFW keys and gamepad input
    based on active GameState.
    """

    def __init__(self):
        self.state: GameState = GameState.MAIN_MENU
        self.keys_pressed: Set[int] = set()
        self.keys_down: Set[int] = set()

        # Callbacks mapped by event name
        self._action_callbacks: Dict[str, list[Callable[[], None]]] = {}

    def set_state(self, new_state: GameState) -> None:
        """Transitions to a new game state and clears transient inputs."""
        self.state = new_state
        self.keys_pressed.clear()

    def register_callback(self, action: str, callback: Callable[[], None]) -> None:
        """Registers a listener for a semantic action (e.g. 'jump', 'menu_up')."""
        if action not in self._action_callbacks:
            self._action_callbacks[action] = []
        self._action_callbacks[action].append(callback)

    def trigger_action(self, action: str) -> None:
        """Dispatches an action to registered listeners."""
        for cb in self._action_callbacks.get(action, []):
            try:
                cb()
            except Exception as e:
                print(f"[INPUT] Error in callback for {action}: {e}")

    def on_key_event(self, window, key: int, scancode: int, action: int, mods: int) -> None:
        """Raw GLFW key callback entry point."""
        if action == glfw.PRESS:
            self.keys_pressed.add(key)
            self.keys_down.add(key)
            self._handle_press(key)
        elif action == glfw.RELEASE:
            self.keys_down.discard(key)

    def on_mouse_button_event(self, window, button: int, action: int, mods: int, x: float, y: float) -> None:
        """Raw GLFW mouse button callback. Left-click acts as menu Select / confirm."""
        if action == glfw.PRESS and button == glfw.MOUSE_BUTTON_LEFT:
            self._handle_mouse_click(x, y)

    def _handle_mouse_click(self, x: float, y: float) -> None:
        """Map a left-click to the appropriate semantic action for the current state."""
        if self.state == GameState.MAIN_MENU:
            self.trigger_action("menu_select")
        elif self.state == GameState.CHARACTER_SELECT:
            self.trigger_action("char_confirm")
        elif self.state == GameState.PAUSED:
            self.trigger_action("pause_select")
        elif self.state in (GameState.GAME_OVER, GameState.VICTORY):
            self.trigger_action("retry")
        elif self.state in (GameState.HOW_TO_PLAY, GameState.SETTINGS):
            self.trigger_action("menu_back")

    def _handle_press(self, key: int) -> None:
        # Global hotkeys
        if key == glfw.KEY_F3:
            self.trigger_action("toggle_debug")
            return
        elif key == glfw.KEY_M:
            self.trigger_action("toggle_mute")
            return

        # State-specific event routing
        if self.state == GameState.MAIN_MENU:
            if key in (glfw.KEY_UP, glfw.KEY_W):
                self.trigger_action("menu_up")
            elif key in (glfw.KEY_DOWN, glfw.KEY_S):
                self.trigger_action("menu_down")
            elif key in (glfw.KEY_ENTER, glfw.KEY_KP_ENTER, glfw.KEY_SPACE):
                self.trigger_action("menu_select")
            elif key == glfw.KEY_ESCAPE:
                self.trigger_action("exit_game")

        elif self.state == GameState.CHARACTER_SELECT:
            if key in (glfw.KEY_LEFT, glfw.KEY_A):
                self.trigger_action("char_prev")
            elif key in (glfw.KEY_RIGHT, glfw.KEY_D):
                self.trigger_action("char_next")
            elif key in (glfw.KEY_ENTER, glfw.KEY_KP_ENTER, glfw.KEY_SPACE):
                self.trigger_action("char_confirm")
            elif key == glfw.KEY_ESCAPE:
                self.trigger_action("menu_back")

        elif self.state == GameState.PLAYING:
            if key in (glfw.KEY_A, glfw.KEY_LEFT):
                self.trigger_action("move_left")
            elif key in (glfw.KEY_D, glfw.KEY_RIGHT):
                self.trigger_action("move_right")
            elif key in (glfw.KEY_W, glfw.KEY_UP, glfw.KEY_SPACE):
                self.trigger_action("jump")
            elif key in (glfw.KEY_S, glfw.KEY_DOWN):
                self.trigger_action("slide")
            elif key in (glfw.KEY_P, glfw.KEY_ESCAPE):
                self.trigger_action("pause")

        elif self.state == GameState.PAUSED:
            if key in (glfw.KEY_UP, glfw.KEY_W):
                self.trigger_action("pause_up")
            elif key in (glfw.KEY_DOWN, glfw.KEY_S):
                self.trigger_action("pause_down")
            elif key in (glfw.KEY_ENTER, glfw.KEY_KP_ENTER, glfw.KEY_SPACE):
                self.trigger_action("pause_select")
            elif key in (glfw.KEY_P, glfw.KEY_ESCAPE):
                self.trigger_action("resume")

        elif self.state in (GameState.GAME_OVER, GameState.VICTORY):
            if key in (glfw.KEY_SPACE, glfw.KEY_R, glfw.KEY_ENTER, glfw.KEY_KP_ENTER):
                self.trigger_action("retry")
            elif key == glfw.KEY_ESCAPE:
                self.trigger_action("return_menu")

        elif self.state in (GameState.HOW_TO_PLAY, GameState.SETTINGS):
            if key in (glfw.KEY_ESCAPE, glfw.KEY_ENTER, glfw.KEY_KP_ENTER, glfw.KEY_SPACE):
                self.trigger_action("menu_back")

    def poll_gamepad(self) -> None:
        """Optional poll for connected gamepad controller."""
        if not glfw.joystick_present(glfw.JOYSTICK_1):
            return

        axes = glfw.get_joystick_axes(glfw.JOYSTICK_1)
        buttons = glfw.get_joystick_buttons(glfw.JOYSTICK_1)
        if not axes or not buttons:
            return

        # D-pad or left analog horizontal
        lx = axes[0]
        if lx < -0.5:
            self.trigger_action("move_left")
        elif lx > 0.5:
            self.trigger_action("move_right")

        # Button A (index 0) = Jump, Button B (index 1) = Slide, Start (index 7) = Pause
        if len(buttons) > 0 and buttons[0] == glfw.PRESS:
            self.trigger_action("jump")
        if len(buttons) > 1 and buttons[1] == glfw.PRESS:
            self.trigger_action("slide")
        if len(buttons) > 7 and buttons[7] == glfw.PRESS:
            self.trigger_action("pause")

    def clear_frame_inputs(self) -> None:
        """Call at end of frame to clear single-press events."""
        self.keys_pressed.clear()

