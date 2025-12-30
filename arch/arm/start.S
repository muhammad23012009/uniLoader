/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2022, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 */
#include "asmdefs.h"

.arch armv8-m.main
.cpu cortex-m33
.thumb

.section .vectors
.global panic_nmi
.global panic_hardfault
.global panic_memfault
.global panic_busfault
.global panic_usagefault
.global panic_securefault

__vectors:
	.long __stack_top
	.long ResetISR
	.long panic_nmi
	.long panic_hardfault
	.long panic_memfault
	.long panic_busfault
	.long panic_usagefault
	.long panic_securefault

	// 171 IRQs, + 1 for stack pointer
	.space (164 * 4)

.type __vectors, %object
.size __vectors, .-__vectors

.section .text

ENTRY(ResetISR)
	cpsid i
	ldr r0, =__vectors
	ldr r1, =0xE000ED08
	str r0, [r1]

	ldr r0, =__stack_top
	msr msp, r0

	mov r1, #0x0
	mov r2, #0x0

	/* main(void* dt, void* kernel, void* ramdisk) */
	b main
END(ResetISR)
