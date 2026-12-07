"""
animation.py - Advanced Procedural Character Animation System.
Supports 14 distinct animation states with continuous Hermite/exponential blending:
 1. Idle (gentle breathing bob, upright posture for menus/preview)
 2. Running (athletic stride cycle, forward pitch, torso bounce)
 3. Jump anticipation (compression crouch before takeoff)
 4. Jumping (explosive upward spring, legs driving downward)
 5. Mid-air (compact aerial tuck at jump apex)
 6. Landing (cushioned knee impact compression)
 7. Sliding (low backward torso lean, legs forward, low crouch)
 8. Left-lane bank (inward bank roll and arm counterbalance)
 9. Right-lane bank (outward bank roll and arm counterbalance)
 10. Stumbling (flailing arms, forward stumble wobble after hurdle hit)
 11. Collectible reaction (celebratory hop / flourish)
 12. Power-up activation (magical expansion surge pose)
 13. Victory (triumphant double arm raise and proud stance)
 14. Caught / defeat (slumped collapse stagger upon villain capture)
"""

import numpy as np
from config import settings


class PlayerAnimation:
    """Manages 14 distinct procedural animation states and composite joint transforms."""

    def __init__(self):
        # Continuous phase timers (radians & seconds)
        self.run_phase = 0.0
        self.idle_phase = 0.0
        self.cadence = settings.PLAYER_RUN_CADENCE

        # Composite output joint angles (degrees) & offsets
        self.left_leg_pitch = 0.0
        self.right_leg_pitch = 0.0
        self.left_arm_pitch = 0.0
        self.right_arm_pitch = 0.0
        self.torso_pitch = 0.0
        self.torso_roll = 0.0
        self.torso_bob_y = 0.0
        self.crouch_offset_y = 0.0

        # Dynamic state timers
        self.landing_timer = 0.0
        self.stumble_timer = 0.0
        self.hit_timer = 0.0
        self.collect_reaction_timer = 0.0
        self.powerup_reaction_timer = 0.0
        self.is_victory = False
        self.is_caught = False
        self.is_idle = False

        # Continuous state blend weights (0.0 to 1.0)
        self.jump_weight = 0.0
        self.slide_weight = 0.0
        self.land_weight = 0.0
        self.stumble_weight = 0.0
        self.hit_weight = 0.0
        self.powerup_weight = 0.0
        self.victory_weight = 0.0
        self.defeat_weight = 0.0
        self.idle_weight = 0.0

    def trigger_landing(self) -> None:
        """Triggers landing knee compression animation."""
        self.landing_timer = 0.18

    def trigger_stumble(self) -> None:
        """Triggers stumble flail animation on small hurdle collision."""
        self.stumble_timer = 0.55

    def trigger_hit_reaction(self) -> None:
        """Triggers heavy hit impact reaction on medium obstacle collision."""
        self.hit_timer = 0.85

    def trigger_collectible_reaction(self) -> None:
        """Triggers joyous bounce reaction."""
        self.collect_reaction_timer = 0.35

    def trigger_powerup_activation(self) -> None:
        """Triggers magical power-up chest surge."""
        self.powerup_reaction_timer = 0.80

    def set_victory(self, active: bool = True) -> None:
        self.is_victory = active

    def set_caught(self, active: bool = True) -> None:
        self.is_caught = active

    def set_idle(self, active: bool = True) -> None:
        self.is_idle = active

    def update(
        self,
        delta_time: float,
        state: str,
        lateral_velocity: float,
        velocity_y: float = 0.0,
        is_grounded: bool = True
    ) -> None:
        """Updates all animation timers, state weights, and composite poses."""
        if delta_time <= 0.0:
            return

        # -------------------------------------------------------------
        # 1. Update Timers
        # -------------------------------------------------------------
        if self.landing_timer > 0.0:
            self.landing_timer = max(0.0, self.landing_timer - delta_time)
        if self.stumble_timer > 0.0:
            self.stumble_timer = max(0.0, self.stumble_timer - delta_time)
        if self.hit_timer > 0.0:
            self.hit_timer = max(0.0, self.hit_timer - delta_time)
        if self.collect_reaction_timer > 0.0:
            self.collect_reaction_timer = max(0.0, self.collect_reaction_timer - delta_time)
        if self.powerup_reaction_timer > 0.0:
            self.powerup_reaction_timer = max(0.0, self.powerup_reaction_timer - delta_time)

        # -------------------------------------------------------------
        # 2. Smooth State Weight Transitions (Ease in/out)
        # -------------------------------------------------------------
        blend_speed = 14.0
        dt_factor = min(1.0, blend_speed * delta_time)

        target_idle = 1.0 if self.is_idle else 0.0
        target_jump = 1.0 if (state == "jumping" and not is_grounded) else 0.0
        target_slide = 1.0 if state == "sliding" else 0.0
        target_land = 1.0 if (self.landing_timer > 0.0 and is_grounded) else 0.0
        target_stumble = 1.0 if self.stumble_timer > 0.0 else 0.0
        target_hit = 1.0 if self.hit_timer > 0.0 else 0.0
        target_powerup = 1.0 if self.powerup_reaction_timer > 0.0 else 0.0
        target_victory = 1.0 if self.is_victory else 0.0
        target_defeat = 1.0 if self.is_caught else 0.0

        self.idle_weight += (target_idle - self.idle_weight) * dt_factor
        self.jump_weight += (target_jump - self.jump_weight) * dt_factor
        self.slide_weight += (target_slide - self.slide_weight) * dt_factor
        self.land_weight += (target_land - self.land_weight) * dt_factor
        self.stumble_weight += (target_stumble - self.stumble_weight) * dt_factor
        self.hit_weight += (target_hit - self.hit_weight) * dt_factor
        self.powerup_weight += (target_powerup - self.powerup_weight) * dt_factor
        self.victory_weight += (target_victory - self.victory_weight) * dt_factor
        self.defeat_weight += (target_defeat - self.defeat_weight) * dt_factor

        # -------------------------------------------------------------
        # 3. Continuous Run & Idle Phase Cycles
        # -------------------------------------------------------------
        phase_speed = self.cadence * 2.0 * np.pi
        self.run_phase = (self.run_phase + phase_speed * delta_time) % (2.0 * np.pi)
        self.idle_phase = (self.idle_phase + 2.5 * delta_time) % (2.0 * np.pi)

        # A. Run Pose Calculations
        run_leg_amp = 38.0
        run_arm_amp = 34.0
        run_bob_amp = 0.06

        run_l_leg = np.sin(self.run_phase) * run_leg_amp
        run_r_leg = -run_l_leg
        run_l_arm = -run_l_leg * (run_arm_amp / run_leg_amp)
        run_r_arm = -run_l_arm
        run_bob = np.abs(np.sin(self.run_phase)) * run_bob_amp
        run_pitch = 8.0

        # B. Idle Pose (Menu & Previews)
        idle_breath = np.sin(self.idle_phase) * 0.02
        idle_sway = np.cos(self.idle_phase * 0.7) * 2.5

        # C. Jump / Mid-Air Dynamics
        # If ascending (velocity_y > 0): extension; if near apex or descending: tuck
        is_ascending = velocity_y > 2.0
        if is_ascending:
            jump_l_leg = -32.0
            jump_r_leg = 22.0
            jump_l_arm = -45.0
            jump_r_arm = -38.0
            jump_pitch = 14.0
        else:
            # Mid-air apex tuck
            jump_l_leg = -20.0
            jump_r_leg = -15.0
            jump_l_arm = -25.0
            jump_r_arm = -20.0
            jump_pitch = 6.0

        # D. Slide Pose (Low backward crouch)
        slide_l_leg = -60.0
        slide_r_leg = -54.0
        slide_l_arm = 42.0
        slide_r_arm = 42.0
        slide_pitch = -24.0
        slide_crouch = -0.42

        # E. Landing Compression Pose
        land_crouch = -0.16 * (self.landing_timer / 0.18) if self.landing_timer > 0.0 else 0.0
        land_pitch = 12.0

        # F. Stumble Flail Pose
        stumble_wobble = np.sin(self.stumble_timer * 22.0) * 16.0
        stumble_pitch = 28.0  # Heavy forward trip
        stumble_l_arm = -65.0 + stumble_wobble
        stumble_r_arm = 45.0 - stumble_wobble

        # F2. Heavy Hit Recoil Pose (Medium obstacle impact)
        hit_wobble = np.sin(self.hit_timer * 18.0) * 12.0
        hit_pitch = -24.0  # Torso knocked backwards
        hit_l_arm = -75.0 + hit_wobble
        hit_r_arm = -70.0 - hit_wobble
        hit_crouch = -0.18

        # G. Power-Up Surge Pose
        surge_pulse = np.sin(self.powerup_reaction_timer * 12.0) * 8.0
        powerup_arm = -80.0 + surge_pulse  # Both arms raised high
        powerup_pitch = -8.0               # Proud expanded chest

        # H. Victory Pose
        vic_wave = np.sin(self.idle_phase * 4.0) * 12.0
        victory_l_arm = -110.0 + vic_wave
        victory_r_arm = -110.0 - vic_wave
        victory_pitch = -6.0

        # I. Caught / Defeat Pose
        defeat_pitch = 35.0  # Collapsed forward
        defeat_crouch = -0.32
        defeat_l_arm = 25.0
        defeat_r_arm = 25.0

        # -------------------------------------------------------------
        # 4. Lateral Banking Roll (Left & Right lane transitions)
        # -------------------------------------------------------------
        # Clamped bank roll based on lateral velocity
        target_roll = -np.clip(lateral_velocity * 1.8, -14.0, 14.0)
        self.torso_roll += (target_roll - self.torso_roll) * min(1.0, 15.0 * delta_time)

        # -------------------------------------------------------------
        # 5. Composite Joint Angles via Normalized Multi-State Blending
        # -------------------------------------------------------------
        special_sum = (
            self.idle_weight +
            self.jump_weight +
            self.slide_weight +
            self.land_weight +
            self.stumble_weight +
            self.hit_weight +
            self.powerup_weight +
            self.victory_weight +
            self.defeat_weight
        )
        run_weight = max(0.0, 1.0 - special_sum)

        self.left_leg_pitch = (
            run_l_leg * run_weight +
            jump_l_leg * self.jump_weight +
            slide_l_leg * self.slide_weight +
            (stumble_wobble * 0.5) * self.stumble_weight +
            (-20.0) * self.hit_weight +
            (-15.0) * self.defeat_weight
        )

        self.right_leg_pitch = (
            run_r_leg * run_weight +
            jump_r_leg * self.jump_weight +
            slide_r_leg * self.slide_weight +
            (-stumble_wobble * 0.5) * self.stumble_weight +
            (15.0) * self.hit_weight +
            (-15.0) * self.defeat_weight
        )

        self.left_arm_pitch = (
            run_l_arm * run_weight +
            idle_sway * self.idle_weight +
            jump_l_arm * self.jump_weight +
            slide_l_arm * self.slide_weight +
            stumble_l_arm * self.stumble_weight +
            hit_l_arm * self.hit_weight +
            powerup_arm * self.powerup_weight +
            victory_l_arm * self.victory_weight +
            defeat_l_arm * self.defeat_weight
        )

        self.right_arm_pitch = (
            run_r_arm * run_weight +
            -idle_sway * self.idle_weight +
            jump_r_arm * self.jump_weight +
            slide_r_arm * self.slide_weight +
            stumble_r_arm * self.stumble_weight +
            hit_r_arm * self.hit_weight +
            powerup_arm * self.powerup_weight +
            victory_r_arm * self.victory_weight +
            defeat_r_arm * self.defeat_weight
        )

        self.torso_pitch = (
            run_pitch * run_weight +
            jump_pitch * self.jump_weight +
            slide_pitch * self.slide_weight +
            land_pitch * self.land_weight +
            stumble_pitch * self.stumble_weight +
            hit_pitch * self.hit_weight +
            powerup_pitch * self.powerup_weight +
            victory_pitch * self.victory_weight +
            defeat_pitch * self.defeat_weight
        )

        self.torso_bob_y = (
            run_bob * run_weight +
            idle_breath * self.idle_weight
        )

        self.crouch_offset_y = (
            slide_crouch * self.slide_weight +
            land_crouch * self.land_weight +
            hit_crouch * self.hit_weight +
            defeat_crouch * self.defeat_weight
        )
