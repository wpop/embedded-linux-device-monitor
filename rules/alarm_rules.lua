-- Alarm rules for embedded-monitor-daemon.
--
-- The C++ daemon will load this file later and use these values
-- instead of hardcoded alarm thresholds.

rules = {
    temperature_max = 70.0,

    voltage_min = 3.0,
    voltage_max = 3.6,

    current_max = 1.0
}
