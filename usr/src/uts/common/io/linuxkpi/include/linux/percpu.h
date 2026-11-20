/*
 * SPDX-License-Identifier: MIT
 * Copyright 2026 The illumos-drm authors
 *
 * Linux's per-CPU variables, reduced (include/linux/percpu-defs.h,
 * GPL-2.0): a per-CPU variable is an array of NR_CPUS elements and the
 * this_cpu_*() operations index it with smp_processor_id(). Unlike
 * Linux's single-instruction operations they are correct only with
 * preemption disabled, which is how their users here call them (Display
 * Core's dc_fpu_begin/end, under preempt_disable()); a read outside gives
 * some CPU's value, as Linux's does after a migration.
 */
#ifndef _LINUX_PERCPU_H
#define	_LINUX_PERCPU_H

#include <linux/types.h>
#include <linux/smp.h>
#include <lkpi/config.h>

#define	DEFINE_PER_CPU(type, name)	__typeof__(type) name[NR_CPUS]
#define	DECLARE_PER_CPU(type, name)	extern __typeof__(type) name[NR_CPUS]

#define	per_cpu(var, cpu)		((var)[(cpu)])
#define	per_cpu_ptr(var, cpu)		(&(var)[(cpu)])
#define	this_cpu_ptr(var)		(&(var)[smp_processor_id()])
#define	this_cpu_read(var)		((var)[smp_processor_id()])
#define	this_cpu_write(var, v)		((var)[smp_processor_id()] = (v))
#define	this_cpu_inc_return(var)	(++(var)[smp_processor_id()])
#define	this_cpu_dec_return(var)	(--(var)[smp_processor_id()])
#define	this_cpu_inc(var)		((void)this_cpu_inc_return(var))
#define	this_cpu_dec(var)		((void)this_cpu_dec_return(var))

#endif
