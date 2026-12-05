#include "../src/HonkFeatureState.hpp"
#include <cassert>
#include <cmath>
#include <cstdint>

int main() {
    static_assert(sizeof(GooseJumpData) == 2536);
    GooseJumpData state{};
    assert(!HonkFeatures::jumpEnabled(&state));
    HonkFeatures::setJumpEnabled(&state, true);
    assert(HonkFeatures::jumpEnabled(&state));
    HonkFeatures::setJumpEnabled(&state, false);
    assert(!HonkFeatures::jumpEnabled(&state));
    HonkFeatures::setGooseColor(&state, 0.25f, 0.5f, 0.75f, 1.0f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.gooseColorRBits, __ATOMIC_ACQUIRE)) == 0.25f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.gooseColorGBits, __ATOMIC_ACQUIRE)) == 0.5f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.gooseColorBBits, __ATOMIC_ACQUIRE)) == 0.75f);
    HonkFeatures::setGooseColor(&state, NAN, -3.0f, 3.0f, 0.4f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.gooseColorRBits, __ATOMIC_ACQUIRE)) == 1.0f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.gooseColorGBits, __ATOMIC_ACQUIRE)) == 0.0f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.gooseColorBBits, __ATOMIC_ACQUIRE)) == 1.0f);
    assert(!HonkFeatures::gooseColorEnabled(&state));
    HonkFeatures::setGooseColorEnabled(&state, true);
    assert(HonkFeatures::gooseColorEnabled(&state));
    HonkFeatures::setGooseColorEnabled(&state, false);
    assert(!HonkFeatures::gooseColorEnabled(&state));

    assert(!HonkFeatures::hoverEnabled(&state));
    HonkFeatures::setHoverEnabled(&state, true);
    assert(HonkFeatures::hoverEnabled(&state));
    HonkFeatures::setHoverEnabled(&state, false);
    assert(!HonkFeatures::hoverEnabled(&state));
    assert(!HonkFeatures::disableNpcShoo(&state));
    HonkFeatures::setDisableNpcShoo(&state, true);
    assert(HonkFeatures::disableNpcShoo(&state));
    HonkFeatures::setDisableNpcShoo(&state, false);
    assert(!HonkFeatures::disableNpcShoo(&state));

    HonkFeatures::setTimeScale(&state, 1.25f);
    assert(std::fabs(HonkFeatures::timeScale(&state) - 1.25f) < 0.0001f);
    HonkFeatures::setTimeScale(&state, 0.0f);
    assert(std::fabs(HonkFeatures::timeScale(&state) - HonkFeatures::kMinimumTimeScale) < 0.0001f);
    HonkFeatures::setTimeScale(&state, 7.0f);
    assert(std::fabs(HonkFeatures::timeScale(&state) - HonkFeatures::kMaximumTimeScale) < 0.0001f);
    HonkFeatures::setTimeScale(&state, NAN);
    assert(std::fabs(HonkFeatures::timeScale(&state) - 1.0f) < 0.0001f);
    HonkFeatures::setTimeScaleEnabled(&state, true);
    assert(HonkFeatures::timeScaleEnabled(&state));

    HonkFeatures::setSizeFactor(&state, 1.5f);
    assert(std::fabs(HonkFeatures::sizeFactor(&state) - 1.5f) < 0.0001f);
    HonkFeatures::setSizeFactor(&state, 0.1f);
    assert(std::fabs(HonkFeatures::sizeFactor(&state) - HonkFeatures::kMinimumSizeFactor) < 0.0001f);
    HonkFeatures::setSizeFactor(&state, 4.0f);
    assert(std::fabs(HonkFeatures::sizeFactor(&state) - HonkFeatures::kMaximumSizeFactor) < 0.0001f);
    HonkFeatures::setSizeFactor(&state, INFINITY);
    assert(std::fabs(HonkFeatures::sizeFactor(&state) - 1.0f) < 0.0001f);
    HonkFeatures::setCameraFactor(&state, 1.5f);
    assert(std::fabs(HonkFeatures::cameraFactor(&state) - 1.5f) < 0.0001f);
    HonkFeatures::setCameraFactor(&state, 8.0f);
    assert(std::fabs(HonkFeatures::cameraFactor(&state) - HonkFeatures::kMaximumCameraFactor) < 0.0001f);
    HonkFeatures::setNpcSizeFactor(&state, 1.5f);
    assert(std::fabs(HonkFeatures::npcSizeFactor(&state) - 1.5f) < 0.0001f);
    HonkFeatures::setNpcSizeFactor(&state, 10.0f);
    assert(std::fabs(HonkFeatures::npcSizeFactor(&state) - HonkFeatures::kMaximumNpcSizeFactor) < 0.0001f);
    HonkFeatures::setNpcSizeFactor(&state, NAN);
    assert(std::fabs(HonkFeatures::npcSizeFactor(&state) - 1.0f) < 0.0001f);
    assert(!HonkFeatures::npcTrackingEnabled(&state));
    HonkFeatures::setNpcTrackingEnabled(&state, true);
    assert(HonkFeatures::npcTrackingEnabled(&state));
    HonkFeatures::setNpcTrackingEnabled(&state, false);
    assert(!HonkFeatures::npcTrackingEnabled(&state));

    assert(!HonkFeatures::freeCameraEnabled(&state));
    assert(!HonkFeatures::setFreeCameraEnabled(&state, true));
    __atomic_store_n(&state.cameraPositionXBits, GooseJumpInput::floatBits(2.0f), __ATOMIC_RELEASE);
    __atomic_store_n(&state.cameraPositionYBits, GooseJumpInput::floatBits(3.0f), __ATOMIC_RELEASE);
    __atomic_store_n(&state.cameraPositionZBits, GooseJumpInput::floatBits(4.0f), __ATOMIC_RELEASE);
    __atomic_store_n(&state.cameraPositionValid, 1u, __ATOMIC_RELEASE);
    assert(HonkFeatures::setFreeCameraEnabled(&state, true));
    assert(HonkFeatures::freeCameraEnabled(&state));
    assert(HonkFeatures::nudgeFreeCamera(&state, 0.5f, -0.5f, 1.0f));
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.freeCameraXBits, __ATOMIC_ACQUIRE)) == 2.5f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.freeCameraYBits, __ATOMIC_ACQUIRE)) == 2.5f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.freeCameraZBits, __ATOMIC_ACQUIRE)) == 5.0f);
    assert(!HonkFeatures::nudgeFreeCamera(&state, 100.0f, 0.0f, 0.0f));
    assert(HonkFeatures::setFreeCameraEnabled(&state, false));
    assert(!HonkFeatures::freeCameraEnabled(&state));
    assert(!HonkFeatures::firstPersonCameraEnabled(&state));

    HonkFeatures::setFirstPersonCameraEnabled(&state, true);
    assert(HonkFeatures::firstPersonCameraEnabled(&state));
    assert(!HonkFeatures::freeCameraEnabled(&state));
    assert(HonkFeatures::setFreeCameraEnabled(&state, true));
    assert(HonkFeatures::freeCameraEnabled(&state));
    assert(!HonkFeatures::firstPersonCameraEnabled(&state));
    HonkFeatures::setFirstPersonCameraEnabled(&state, false);
    assert(!HonkFeatures::firstPersonCameraEnabled(&state));

    assert((HonkFeatures::flags(&state) & HonkFeatures::kCameraPositionReadout) == 0);
    HonkFeatures::setCameraPositionReadoutEnabled(&state, true);
    assert((HonkFeatures::flags(&state) & HonkFeatures::kCameraPositionReadout) != 0);
    __atomic_store_n(&state.cameraPositionValid, 1u, __ATOMIC_RELEASE);
    HonkFeatures::setCameraPositionReadoutEnabled(&state, false);
    assert((HonkFeatures::flags(&state) & HonkFeatures::kCameraPositionReadout) == 0);
    assert(__atomic_load_n(&state.cameraPositionValid, __ATOMIC_ACQUIRE) == 0);

    HonkFeatures::setSpeedFactor(&state, 1.75f);
    assert(std::fabs(HonkFeatures::speedFactor(&state) - 1.75f) < 0.0001f);
    HonkFeatures::setSpeedFactor(&state, -50.0f);
    assert(std::fabs(HonkFeatures::speedFactor(&state) - HonkFeatures::kMinimumSpeedFactor) < 0.0001f);
    HonkFeatures::setSpeedFactor(&state, 500.0f);
    assert(std::fabs(HonkFeatures::speedFactor(&state) - HonkFeatures::kMaximumSpeedFactor) < 0.0001f);
    HonkFeatures::setSpeedFactor(&state, NAN);
    assert(std::fabs(HonkFeatures::speedFactor(&state) - 1.0f) < 0.0001f);

    HonkFeatures::setJumpImpulse(&state, 4.25f);
    auto *impulseBits = reinterpret_cast<volatile uint32_t *>(&state.jumpImpulse);
    assert(std::fabs(GooseJumpInput::bitsFloat(__atomic_load_n(impulseBits, __ATOMIC_ACQUIRE)) - 4.25f) < 0.0001f);
    HonkFeatures::setJumpImpulse(&state, INFINITY);
    assert(std::fabs(GooseJumpInput::bitsFloat(__atomic_load_n(impulseBits, __ATOMIC_ACQUIRE)) - 2.5f) < 0.0001f);

    assert(HonkFeatures::validTeleport(-54.1f, 1.6f, 1.5f));
    assert(!HonkFeatures::validTeleport(NAN, 0, 0));
    assert(!HonkFeatures::validTeleport(0, INFINITY, 0));
    assert(!HonkFeatures::validTeleport(100.01f, 0, 0));
    assert(HonkFeatures::publishTeleport(&state, -23.3f, 1.3f, 2.2f));
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.targetXBits, __ATOMIC_ACQUIRE)) == -23.3f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.targetYBits, __ATOMIC_ACQUIRE)) == 1.3f);
    assert(GooseJumpInput::bitsFloat(__atomic_load_n(&state.targetZBits, __ATOMIC_ACQUIRE)) == 2.2f);
    assert(__atomic_load_n(&state.command, __ATOMIC_ACQUIRE) == HonkFeatures::kCommandTeleport);
    assert(!HonkFeatures::publishTeleport(&state, NAN, 0, 0));
    assert(!HonkFeatures::publishCommand(&state, 0));
    assert(HonkFeatures::publishCommand(&state, HonkFeatures::kCommandSavePosition));
    assert(__atomic_load_n(&state.command, __ATOMIC_ACQUIRE) == HonkFeatures::kCommandSavePosition);
    for (uint32_t command = HonkFeatures::kCommandCreateSphere;
         command <= HonkFeatures::kCommandCreateCube; ++command) {
        assert(HonkFeatures::publishCommand(&state, command));
        assert(__atomic_load_n(&state.command, __ATOMIC_ACQUIRE) == command);
    }
    assert(HonkFeatures::publishCommand(&state, HonkFeatures::kCommandDestroySpawned));
    assert(__atomic_load_n(&state.command, __ATOMIC_ACQUIRE) == HonkFeatures::kCommandDestroySpawned);
    assert(HonkFeatures::publishCommand(&state, HonkFeatures::kCommandTeleportToCamera));
    assert(__atomic_load_n(&state.command, __ATOMIC_ACQUIRE) == HonkFeatures::kCommandTeleportToCamera);
    assert(!HonkFeatures::publishCommand(&state, HonkFeatures::kCommandTeleportToCamera + 1));

    // Reset is a one-tap safe baseline for persisted and active settings.
    HonkFeatures::setJumpEnabled(&state, false);
    HonkFeatures::setJumpImpulse(&state, 7.0f);
    HonkFeatures::setSpeedFactor(&state, 1.8f);
    HonkFeatures::setHoverEnabled(&state, true);
    HonkFeatures::setTimeScale(&state, 1.5f);
    HonkFeatures::setTimeScaleEnabled(&state, true);
    HonkFeatures::setSizeFactor(&state, 1.8f);
    HonkFeatures::setCameraFactor(&state, 1.7f);
    HonkFeatures::setNpcSizeFactor(&state, 1.7f);
    HonkFeatures::setNpcTrackingEnabled(&state, true);
    HonkFeatures::setDisableNpcShoo(&state, true);
    HonkFeatures::setGooseColor(&state, 0.2f, 0.3f, 0.4f);
    HonkFeatures::setGooseColorEnabled(&state, true);
    HonkFeatures::setFirstPersonCameraEnabled(&state, true);
    assert(GooseJumpInput::enqueue(&state.pendingState, 12.0f));
    assert(GooseJumpInput::enqueue(&state.pendingState, 12.1f));
    __atomic_store_n(&state.savedPositionValid, 1u, __ATOMIC_RELEASE);
    assert(HonkFeatures::publishCommand(&state, HonkFeatures::kCommandSavePosition));
    HonkFeatures::resetToDefaults(&state, 2.5f);
    assert(HonkFeatures::jumpEnabled(&state));
    assert(std::fabs(HonkFeatures::speedFactor(&state) - 1.0f) < 0.0001f);
    assert(std::fabs(GooseJumpInput::bitsFloat(__atomic_load_n(impulseBits, __ATOMIC_ACQUIRE)) - 2.5f) < 0.0001f);
    assert(!HonkFeatures::hoverEnabled(&state));
    assert(!HonkFeatures::timeScaleEnabled(&state));
    assert(std::fabs(HonkFeatures::timeScale(&state) - 1.0f) < 0.0001f);
    assert(std::fabs(HonkFeatures::sizeFactor(&state) - 1.0f) < 0.0001f);
    assert(std::fabs(HonkFeatures::cameraFactor(&state) - 1.0f) < 0.0001f);
    assert(std::fabs(HonkFeatures::npcSizeFactor(&state) - 1.0f) < 0.0001f);
    assert(!HonkFeatures::npcTrackingEnabled(&state));
    assert(!HonkFeatures::disableNpcShoo(&state));
    assert(!HonkFeatures::gooseColorEnabled(&state));
    assert(!HonkFeatures::firstPersonCameraEnabled(&state));
    assert(!HonkFeatures::freeCameraEnabled(&state));
    assert(GooseJumpInput::pendingCount(__atomic_load_n(&state.pendingState, __ATOMIC_ACQUIRE)) == 0);
    assert(__atomic_load_n(&state.savedPositionValid, __ATOMIC_ACQUIRE) == 0);
    assert(__atomic_load_n(&state.command, __ATOMIC_ACQUIRE) == HonkFeatures::kCommandDestroySpawned);
}
