/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2025, Ivaylo Ivanov <ivo.ivanov.ivanov1@gmail.com>
 */

ENTRY(_start);

OUTPUT_FORMAT("elf32-littlearm")
OUTPUT_ARCH(arm)
TARGET(binary)


MEMORY
{
	PROGRAM_FLASH0 (rx) : ORIGIN = 0x0, LENGTH = 0x100000
	SRAM (rwx) : ORIGIN = 0x20000000, LENGTH = 0x60000
}

SECTIONS
{
	.text : ALIGN(4) {
		FILL(0xff)
		KEEP(*(.vectors))
		. = ALIGN(4);

		__data_section_start = .;
		LONG(LOADADDR(.data));
		LONG(SIZEOF(.data));
		LONG(ADDR(.data));
		__data_section_end = .;

		KEEP(*(.text.start))
		*(.text)
		*(.text.*)
		*(.rodata .rodata.* .constdata .constdata.*)
		. = ALIGN(4);
	} > PROGRAM_FLASH0

	.data : ALIGN(4) {
		FILL(0xff)
		*(.data)
		*(.data.*)
		. = ALIGN(4);
	} > SRAM AT>PROGRAM_FLASH0

	.bss (NOLOAD) : ALIGN(4) {
		*(.bss)
		*(.bss.*)
		. = ALIGN(4);
	} > SRAM AT> SRAM

	_StackSize = 0x1000;
	.stack ORIGIN(SRAM) + LENGTH(SRAM) - _StackSize - 0 (NOLOAD) : ALIGN(4) {
		__stack_top = .;
		. = ALIGN(4);
		__stack_bottom = __stack_top + _StackSize;
	} > SRAM

	_end = .;
}
