import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MENU = (ROOT / "src/HonkMenuOverlay.mm").read_text()
HELPER = (ROOT / "src/jump_helper.S").read_text()


class HonkMenuPortTests(unittest.TestCase):
    def test_native_feature_state_bounds_and_dispatch(self):
        with tempfile.TemporaryDirectory(prefix="honk-state-test-") as temp:
            executable = Path(temp) / "state-test"
            subprocess.run(["c++", "-std=c++17", "-O2", "-pthread",
                            str(ROOT / "tools/test_honk_feature_state.cpp"), "-o", str(executable)],
                           check=True)
            subprocess.run([str(executable)], check=True)

    def test_menu_is_pass_through_and_multitouch_capable(self):
        self.assertIn("@implementation HonkPassthroughView", MENU)
        self.assertIn("return hit == self ? nil : hit", MENU)
        self.assertIn("gHonkRoot.multipleTouchEnabled = YES", MENU)
        self.assertIn("gHonkRoot.exclusiveTouch = NO", MENU)
        self.assertIn("gHonkPanel.multipleTouchEnabled = YES", MENU)

    def test_reset_defaults_control_clears_persisted_and_live_mod_state(self):
        self.assertIn('HonkButton(@"Reset", -2', MENU)
        self.assertIn('if (button.tag == -2)', MENU)
        self.assertIn('Reset Honk-Menu settings?', MENU)
        self.assertIn('resetToDefaults(gHonkState, GOOSE_JUMP_IMPULSE)', MENU)
        self.assertIn('[defaults removeObjectForKey:key]', MENU)
        for key in ("HonkMenu.JumpImpulse", "HonkMenu.TimeScaleEnabled",
                    "HonkMenu.FreeCameraStep", "HonkMenu.GooseColorEnabled"):
            self.assertIn(f'@"{key}"', MENU)
        state = (ROOT / "src/HonkFeatureState.hpp").read_text()
        self.assertIn("inline void resetToDefaults", state)
        self.assertIn("kCommandDestroySpawned", state)

    def test_only_supported_categories_present_functional_controls(self):
        for title in ("Move", "Teleport", "Camera", "Goose/NPC", "World", "Experimental"):
            self.assertIn(f'@"{title}"', MENU)
        for control in ("Save goose position", "Restore saved position", "Horizontal speed",
                        "Jump impulse", "Starting area", "Geesus clip",
                        "Create at the goose", "Remove test primitive", "Sphere", "Cube",
                        "NPC tracking markers"):
            self.assertIn(control, MENU)
        self.assertIn("Unavailable in this build", MENU)
        self.assertIn("Collision stays enabled; this is not noclip", MENU)
        self.assertIn("ignore-pair state getter", MENU)
        self.assertIn("NPC size (active people)", MENU)
        self.assertIn("Camera position: waiting for gameplay", MENU)
        self.assertIn("Teleport goose to current camera", MENU)
        for control in ("Free camera", "Free camera move step", "First-person camera", "Forward", "Back"):
            self.assertIn(control, MENU)
        self.assertIn("Camera.main", MENU)
        self.assertIn("Transform.get_position", HELPER)
        self.assertIn("HONK_CAMERA_POSITION_VALID_OFFSET", HELPER)
        camera_gate = HELPER.index("tbz     w10, #7, .Ldone_return")
        camera_call = HELPER.index("goose_reloc_camera_main_position:")
        self.assertLess(camera_gate, camera_call)
        self.assertIn("setCameraPositionReadoutEnabled(gHonkState, page == 2)", MENU)
        self.assertIn("kCommandTeleportToCamera", MENU)
        self.assertIn("goose_camera_free_hook", HELPER)
        self.assertIn("Goose.cameraTransform", HELPER)
        self.assertIn("Goose.head", HELPER)
        self.assertIn("clear free-camera and first-person modes", HELPER)
        self.assertIn("goose_color_update", HELPER)
        self.assertIn("Material.GetColor(string)", HELPER)
        self.assertIn("Material.set_color", HELPER)
        self.assertIn("Force Unity's lazy _Color literal initialization", HELPER)
        self.assertIn("goose_reloc_color_material_bootstrap", HELPER)
        self.assertIn("Transform.set_position", HELPER)
        self.assertIn("goose_reloc_camera_firstperson_get_forward", HELPER)
        self.assertIn("goose_reloc_camera_firstperson_get_rotation", HELPER)
        first_person = HELPER[HELPER.index(".Lcamera_first_person:"):HELPER.index(".Lcamera_follow_original:", HELPER.index(".Lcamera_first_person:"))]
        self.assertIn("stp     x19, x20, [sp, #0]", first_person)
        self.assertIn("ldp     x19, x20, [sp, #0]", first_person)
        self.assertIn("setFirstPersonCameraEnabled", MENU)
        for supported in ("Float / hold height", "Custom game speed", "Goose size", "Goose color",
                          "NPC size (active people)", "NPC tracking markers",
                          "Follow camera distance", "Disable NPC shoo"):
            self.assertIn(supported, MENU)
        for key in ("HonkMenu.FloatEnabled", "HonkMenu.TimeScaleEnabled",
                    "HonkMenu.TimeScale", "HonkMenu.SizeFactor", "HonkMenu.CameraFactor",
                    "HonkMenu.DisableNpcShoo", "HonkMenu.NpcSizeFactor",
                    "HonkMenu.NpcTracking"):
            self.assertIn(key, MENU)

    def test_ui_dispatches_commands_without_calling_unity(self):
        self.assertIn("HonkFeatures::publishCommand(gHonkState, HonkFeatures::kCommandSavePosition)", MENU)
        self.assertIn("HonkFeatures::publishCommand(gHonkState, HonkFeatures::kCommandRestorePosition)", MENU)
        self.assertIn("HonkFeatures::publishTeleport(gHonkState, p.x, p.y, p.z)", MENU)
        self.assertNotIn("Transform.set_position", MENU)
        self.assertNotIn("GameObject.Find", MENU)

    def test_physics_dispatch_uses_verified_rigidbody_methods(self):
        import sys
        sys.path.insert(0, str(ROOT / "tools"))
        import build_ipa
        expected = {
            "goose_reloc_speed_get_velocity": 0x101E15850,
            "goose_reloc_speed_set_velocity": 0x101E158FC,
            "goose_reloc_get_position": 0x101E16108,
            "goose_reloc_move_position": 0x101E16454,
            "goose_reloc_teleport_clear_velocity": 0x101E158FC,
            "goose_reloc_hover_kinematic": 0x101E15DA8,
            "goose_reloc_hover_get_velocity": 0x101E15850,
            "goose_reloc_hover_set_velocity": 0x101E158FC,
            "goose_reloc_component_transform": 0x101DBA100,
            "goose_reloc_create_primitive": 0x101DC3204,
            "goose_reloc_spawn_goose_position": 0x101E16108,
            "goose_reloc_spawn_get_transform": 0x101DC3638,
            "goose_reloc_spawn_set_position": 0x101DEAE6C,
            "goose_reloc_destroy_spawned": 0x101DD344C,
            "goose_reloc_npc_component_transform": 0x101DBA100,
            "goose_reloc_npc_transform_get_scale": 0x101DEB834,
            "goose_reloc_npc_apply_transform": 0x101DBA100,
            "goose_reloc_npc_transform_set_scale": 0x101DEB8E0,
            "goose_reloc_npc_esp_transform": 0x101DBA100,
            "goose_reloc_npc_esp_world_position": 0x101DEADC0,
            "goose_reloc_npc_camera_main": 0x101DB8128,
            "goose_reloc_npc_world_to_screen": 0x101DB7A64,
            "goose_reloc_npc_screen_width": 0x101DE2A24,
            "goose_reloc_npc_screen_height": 0x101DE2A84,
            "goose_reloc_camera_main_position": 0x101DB8128,
            "goose_reloc_camera_transform_position": 0x101DBA100,
            "goose_reloc_camera_get_position": 0x101DEADC0,
            "goose_reloc_transform_get_scale": 0x101DEB834,
            "goose_reloc_transform_set_scale": 0x101DEB8E0,
            "goose_reloc_rate_get_time_scale": 0x101DE9FE0,
            "goose_reloc_set_time_scale": 0x101DEA040,
        }
        for symbol, va in expected.items():
            self.assertEqual(build_ipa.RELOCS[symbol][1], va)
            self.assertIn(symbol + ":", HELPER)
        self.assertIn("stlr    wzr, [x10]", HELPER)
        self.assertIn("b.le    .Lafter_command", HELPER)
        self.assertIn("Rigidbody.MovePosition", HELPER)

    def test_teleport_guard_and_speed_multiplier_are_in_physics_helper(self):
        self.assertIn("HONK_SPEED_FACTOR_OFFSET", HELPER)
        self.assertIn("HONK_TARGET_X_OFFSET", HELPER)
        self.assertIn("HONK_SAVED_VALID_OFFSET", HELPER)
        self.assertIn("scvtf   s3, w10", HELPER)
        self.assertIn("fabs    s4, s0", HELPER)
        self.assertIn("fadd    s1, s1, s3", HELPER)

    def test_float_size_and_time_controls_are_game_thread_operations(self):
        for offset in ("HONK_HOVER_ENABLED_OFFSET", "HONK_TIME_SCALE_OFFSET",
                       "HONK_SIZE_FACTOR_OFFSET", "HONK_BASE_SCALE_X_OFFSET",
                       "HONK_NPC_SIZE_FACTOR_OFFSET", "HONK_NPC_SCALE_TABLE_OFFSET"):
            self.assertIn(offset, HELPER)
        self.assertIn(".Lrestore_time_scale", HELPER)
        self.assertIn("UnityEngine.Time.set_timeScale", HELPER)
        self.assertIn("Transform.set_localScale", HELPER)
        self.assertIn("Camera.WorldToScreenPoint(Vector3)", HELPER)
        self.assertIn("Rigidbody.set_velocity", HELPER)
        self.assertIn("100% size with tracking off is the normal inactive state", HELPER)

    def test_camera_and_npc_shoo_hooks_use_pinned_mappings(self):
        import sys
        sys.path.insert(0, str(ROOT / "tools"))
        import build_ipa
        self.assertEqual(build_ipa.SHOO_HOOK_VA, 0x10107D13C)
        self.assertEqual(build_ipa.SHOO_HOOK_ORIGINAL, 0xA9BE4FF4)
        self.assertEqual(build_ipa.SHOO_GUARD_VA, build_ipa.HELPER_VA + 0x1000)
        self.assertIn("Goose.gooseCameraHelper", HELPER)
        self.assertIn("GooseCameraHelper.distance", HELPER)
        self.assertIn("Body.shooReadiness.timeAllowedToShooAgain", HELPER)
        self.assertIn("Capture and scale each live Body", HELPER)
        self.assertIn("goose_reloc_shoo_continue", HELPER)
        self.assertIn("str     wzr, [x22, #HONK_SCALE_CAPTURED_OFFSET]", HELPER)
        self.assertIn("str     wzr, [x22, #HONK_CAMERA_CAPTURED_OFFSET]", HELPER)

    def test_component_manifest_lists_all_currently_implemented_honk_actions(self):
        import sys
        sys.path.insert(0, str(ROOT / "tools"))
        import build_components
        expected = {
            "follow-camera-distance", "disable-npc-shoo", "npc-size-all-active-bodies",
            "npc-world-screen-markers", "teleport-to-current-camera", "spawn-and-replace-unity-primitive",
            "camera-position-readout", "free-camera-world-axis-move", "first-person-camera",
            "teleport-to-current-camera",
            "destroy-last-primitive", "experimental-out-of-bounds-teleport",
            "goose-color-hue",
        }
        self.assertTrue(expected.issubset(set(build_components.HONK_MENU_ACTIONS)))


if __name__ == "__main__":
    unittest.main(verbosity=2)
