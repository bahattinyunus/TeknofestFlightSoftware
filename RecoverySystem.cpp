#include "RecoverySystem.h"

RecoverySystem::RecoverySystem(uint8_t drogue_pin, uint8_t main_pin)
  : drogue_pin_(drogue_pin),
    main_pin_(main_pin),
    armed_(false),
    drogue_deployed_(false),
    main_deployed_(false),
    drogue_firing_(false),
    main_firing_(false),
    drogue_fire_start_ms_(0),
    main_fire_start_ms_(0) {}

void RecoverySystem::begin() {
  // Drive pins LOW before enabling OUTPUT to prevent power-on glitches
  digitalWrite(drogue_pin_, LOW);
  digitalWrite(main_pin_, LOW);
  pinMode(drogue_pin_, OUTPUT);
  pinMode(main_pin_, OUTPUT);
  digitalWrite(drogue_pin_, LOW);
  digitalWrite(main_pin_, LOW);
  armed_ = false;
}

void RecoverySystem::arm() {
  armed_ = true;
}

void RecoverySystem::disarm() {
  armed_ = false;
  drogue_firing_ = false;
  main_firing_ = false;
  digitalWrite(drogue_pin_, LOW);
  digitalWrite(main_pin_, LOW);
}

bool RecoverySystem::fireDrogue() {
  if (!armed_ || drogue_deployed_) {
    return false;
  }
  digitalWrite(drogue_pin_, HIGH);
  drogue_deployed_ = true;
  drogue_firing_ = true;
  drogue_fire_start_ms_ = millis();
  return true;
}

bool RecoverySystem::fireMain() {
  if (!armed_ || main_deployed_) {
    return false;
  }
  digitalWrite(main_pin_, HIGH);
  main_deployed_ = true;
  main_firing_ = true;
  main_fire_start_ms_ = millis();
  return true;
}

void RecoverySystem::update() {
  const uint32_t now = millis();
  if (drogue_firing_ && (now - drogue_fire_start_ms_ >= PYRO_FIRE_DURATION_MS)) {
    digitalWrite(drogue_pin_, LOW);
    drogue_firing_ = false;
  }
  if (main_firing_ && (now - main_fire_start_ms_ >= PYRO_FIRE_DURATION_MS)) {
    digitalWrite(main_pin_, LOW);
    main_firing_ = false;
  }
}

uint8_t RecoverySystem::getTeknofestStatus() const {
  if (drogue_deployed_ && main_deployed_) {
    return 4;
  }
  if (drogue_deployed_) {
    return 2;
  }
  if (main_deployed_) {
    return 3;
  }
  return 1;
}
