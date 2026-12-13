//============================================================================
// Copyright (C) 2026 Sunny Matato
//
// This program is free software. It comes without any warranty, to
// the extent permitted by applicable law. You can redistribute it
// and/or modify it under the terms of the Do What The Fuck You Want
// To Public License, Version 2, as published by Sam Hocevar.
// See http://www.wtfpl.net/ for more details.
//============================================================================
#include <stdio.h>
#include <stdlib.h>

#include "sm_port.h"
#include "sm_assert.h"
#include "sm_tracer.h"

//============================================================================
// SM_ASSERT =================================================================
SM_NORETURN void SM_onAssert(char const *module, int label) SM_RETT {
    fprintf(stderr, "ASSERT: %s:%d\n", module, label);
    exit(-1);
}

//============================================================================
// SM_Tracer output ==========================================================
void SM_Tracer_flushByte_(unsigned char byte_) {
    (void)putchar((int)byte_);
}
