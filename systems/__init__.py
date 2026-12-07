"""
systems package - Collision, spawning, scoring, and chase systems.
"""

from systems.collision import CollisionSystem, check_aabb_overlap
from systems.scoring import ScoreManager
from systems.spawning import SpawningManager
from systems.chase import ChaseManager, STATE_SAFE, STATE_WARNING, STATE_CRITICAL, STATE_CAUGHT
from systems.powerup import PowerUpManager, ActivePowerUp
from systems.input import InputManager, GameState
from systems.audio import AudioManager

__all__ = [
    "CollisionSystem",
    "check_aabb_overlap",
    "ScoreManager",
    "SpawningManager",
    "ChaseManager",
    "PowerUpManager",
    "ActivePowerUp",
    "InputManager",
    "GameState",
    "AudioManager",
    "STATE_SAFE",
    "STATE_WARNING",
    "STATE_CRITICAL",
    "STATE_CAUGHT"
]
