# SPDX-License-Identifier: MIT
# Copyright 2026 The illumos-drm authors
#
# Evaluates Linux's own amdgpu Kbuild Makefiles with GNU make for the
# illumos configuration (CONFIGS below) and prints the objects of amdgpu.ko
# as TUs relative to drivers/gpu/drm/amd/amdgpu (gen-tus.sh post-processes
# them). Nothing of the Makefiles is copied; they are read in place.
#
#   gmake -s -f gen-tus.mk LINUX=<full linux checkout> print
src := $(LINUX)/drivers/gpu/drm/amd/amdgpu
# Southern Islands (GCN 1.0: Tahiti, Pitcairn, Cape Verde, Oland, Hainan)
CONFIG_DRM_AMDGPU_SI := y
# Display Core for DCE 11.x (Polaris, VI) and later; SI display stays on
# dce_v6_0 (DC_SI off). DC_FP: DCN's floating-point parts (DML, DML2 and
# the DCN resource pools), which every DCN GPU needs (Navi 14).
CONFIG_DRM_AMD_DC := y
CONFIG_DRM_AMD_DC_FP := y
# Markers for the per-object FPU flags (the fp target below); Linux's x86
# values are in usr/src/uts/intel/amdgpu/Makefile.
CC_FLAGS_FPU := @FPU@
CC_FLAGS_NO_FPU := @NOFPU@
# Left out for now: CIK, DC_SI, KFD, ACP,
# ISP, HMM, compat ioctls, vga_switcheroo (ATPX is GPL-2.0), ACPI, procfs
# fdinfo, perf PMU.
include $(src)/Makefile
print:
	@echo $(amdgpu-y)
# The objects Linux compiles with $(CC_FLAGS_FPU) (CFLAGS_<object>, not
# CFLAGS_REMOVE_), relative to drivers/gpu/drm/amd/amdgpu.
fp:
	@echo $(foreach v,$(filter-out CFLAGS_REMOVE_%,$(filter CFLAGS_%,$(.VARIABLES))),$(if $(findstring @FPU@,$($(v))),$(patsubst CFLAGS_%,%,$(v))))
