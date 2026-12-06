#ifndef RECOVERY_SYSTEM_H
#define RECOVERY_SYSTEM_H

#include <Arduino.h>

#ifndef PYRO_FIRE_DURATION_MS
#define PYRO_FIRE_DURATION_MS 1500UL
#endif

/**
 * @brief Flight-safe non-blocking dual-deployment parachute recovery controller.
 *
 * Manages drogue (apogee) and main (low-altitude) pyrotechnic channels with:
 * - Safe LOW initialization before configuring pins as OUTPUT
 * - Explicit arming interlock (prevents ground misfire)
 * - Non-blocking timed ignition cutoff (never stalls the 500 Hz control loop)
 * - TEKNOFEST 4-state parachute telemetry status code (1..4)
 */
class RecoverySystem {
  public:
    RecoverySystem(uint8_t drogue_pin, uint8_t main_pin);

    void begin();
    void arm();
    void disarm();
    void update();

    bool fireDrogue();
    bool fireMain();

    bool isArmed() const { return armed_; }
    bool isDrogueDeployed() const { return drogue_deployed_; }
    bool isMainDeployed() const { return main_deployed_; }
    bool isDrogueFiring() const { return drogue_firing_; }
    bool isMainFiring() const { return main_firing_; }

    /**
     * @brief Returns TEKNOFEST official parachute status code:
     * 1 = None, 2 = Drogue only, 3 = Main only, 4 = Both deployed.
     */
    uint8_t getTeknofestStatus() const;

  private:
    uint8_t drogue_pin_;
    uint8_t main_pin_;
    bool armed_;
    bool drogue_deployed_;
    bool main_deployed_;
    bool drogue_firing_;
    bool main_firing_;
    uint32_t drogue_fire_start_ms_;
    uint32_t main_fire_start_ms_;
};

#endif  // RECOVERY_SYSTEM_H
