#ifndef TELEMETRY_VALIDATION_H
#define TELEMETRY_VALIDATION_H

#include <type_traits>

#include "telemetry_types.h"
#include "telemetry_fields.h"

//=============================================================================*
// Telemetry Field Validation
//=============================================================================*

#define TELEMETRY_VALIDATE_ls(id, member, type) \
    static_assert( \
        std::is_same<decltype(low_speed_telemetry_data_t::member), type>::value, \
        "Low-speed telemetry type mismatch: " #member \
    );

#define TELEMETRY_VALIDATE_hs(id, member, type) \
    static_assert( \
        std::is_same<decltype(high_speed_telemetry_data_t::member), type>::value, \
        "High-speed telemetry type mismatch: " #member \
    );

#define TELEMETRY_VALIDATE(packet, id, member, type) \
    TELEMETRY_VALIDATE_##packet(id, member, type)

// Generate validation checks from the master field table.
TELEMETRY_FIELDS(TELEMETRY_VALIDATE)

// Clean up temporary macros.
#undef TELEMETRY_VALIDATE
#undef TELEMETRY_VALIDATE_ls
#undef TELEMETRY_VALIDATE_hs

#endif