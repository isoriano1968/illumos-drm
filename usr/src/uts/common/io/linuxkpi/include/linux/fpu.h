/*
 * SPDX-License-Identifier: MIT
 * Copyright 2026 The illumos-drm authors
 *
 * Linux's architecture-neutral kernel FPU header (include/linux/fpu.h):
 * on x86 it is <asm/fpu/api.h>, the kernel FPU sections over illumos
 * kernel_fpu_begin/end. Display Core's dc_fpu.c includes it, and its
 * per-CPU nesting counter needs <linux/percpu.h>.
 */
#ifndef _LINUX_FPU_H
#define	_LINUX_FPU_H

#include <asm/fpu/api.h>
#include <linux/percpu.h>
#include <linux/preempt.h>

#endif
