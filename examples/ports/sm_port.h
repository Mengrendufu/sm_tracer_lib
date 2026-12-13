//============================================================================
// Copyright (C) 2026 Sunny Matato
//
// This program is free software. It comes without any warranty, to
// the extent permitted by applicable law. You can redistribute it
// and/or modify it under the terms of the Do What The Fuck You Want
// To Public License, Version 2, as published by Sam Hocevar.
// See http://www.wtfpl.net/ for more details.
//============================================================================
#ifndef SM_PORT_H_
#define SM_PORT_H_

// Contract layer ============================================================
// The tracer sources use the SM_* contract macros; the port supplies them.
// This host port maps them onto QuantumLeaps DBC (MIT).
#include "dbc_assert.h"

#define SM_DEFINE_MODULE(name_) DBC_MODULE_NAME(name_)
#define SM_ERROR(dummy_)        DBC_ERROR(__LINE__)
#define SM_ASSERT(cond_)        DBC_ASSERT(__LINE__, (cond_))
#define SM_ALLEGE(cond_)        DBC_ALLEGE(__LINE__, (cond_))
#define SM_REQUIRE(cond_)       DBC_REQUIRE(__LINE__, (cond_))
#define SM_ENSURE(cond_)        DBC_ENSURE(__LINE__, (cond_))

// SM_Tracer port. ===========================================================
// The target project supplies this header. Override these before
// "sm_tracer.h" is included:
//
// #define SMT_REET reentrant
// #define SMT_CRITICAL_SECTION_ENTRY() ...
// #define SMT_CRITICAL_SECTION_EXIT()  ...

#endif // SM_PORT_H_
