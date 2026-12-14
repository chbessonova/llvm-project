// REQUIRES: x86-registered-target, aarch64-registered-target
//
// Cover objects without section payloads from empty assembly, BSS and
// common symbols, and an empty IR module.
//
// RUN: rm -rf %t && split-file %s %t
//
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %t/empty.s \
// RUN:   -o %t/x64.empty.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %t/empty.s -o %t/x64.empty.cas.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %t/empty.s \
// RUN:   -o %t/x64.empty.casid
// RUN: cmp %t/x64.empty.obj %t/x64.empty.cas.obj
// RUN: cmp %t/x64.empty.casid %t/x64.empty.cas.obj.casid
//
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %t/bss.s \
// RUN:   -o %t/x64.bss.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %t/bss.s -o %t/x64.bss.cas.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %t/bss.s \
// RUN:   -o %t/x64.bss.casid
// RUN: cmp %t/x64.bss.obj %t/x64.bss.cas.obj
// RUN: cmp %t/x64.bss.casid %t/x64.bss.cas.obj.casid
//
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj %t/empty.s \
// RUN:   -o %t/a64.empty.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %t/empty.s -o %t/a64.empty.cas.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %t/empty.s \
// RUN:   -o %t/a64.empty.casid
// RUN: cmp %t/a64.empty.obj %t/a64.empty.cas.obj
// RUN: cmp %t/a64.empty.casid %t/a64.empty.cas.obj.casid
//
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj %t/bss.s \
// RUN:   -o %t/a64.bss.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %t/bss.s -o %t/a64.bss.cas.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %t/bss.s \
// RUN:   -o %t/a64.bss.casid
// RUN: cmp %t/a64.bss.obj %t/a64.bss.cas.obj
// RUN: cmp %t/a64.bss.casid %t/a64.bss.cas.obj.casid
//
// RUN: env -u LLVM_TEST_CAS_BACKEND llc -mtriple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %t/empty.ll \
// RUN:   -o %t/x64.ll.obj
// RUN: llc -mtriple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %t/empty.ll -o %t/x64.ll.cas.obj
// RUN: llc -mtriple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %t/empty.ll \
// RUN:   -o %t/x64.ll.casid
// RUN: cmp %t/x64.ll.obj %t/x64.ll.cas.obj
// RUN: cmp %t/x64.ll.casid %t/x64.ll.cas.obj.casid
// RUN: env -u LLVM_TEST_CAS_BACKEND llc -mtriple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj %t/empty.ll \
// RUN:   -o %t/a64.ll.obj
// RUN: llc -mtriple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %t/empty.ll -o %t/a64.ll.cas.obj
// RUN: llc -mtriple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %t/empty.ll \
// RUN:   -o %t/a64.ll.casid
// RUN: cmp %t/a64.ll.obj %t/a64.ll.cas.obj
// RUN: cmp %t/a64.ll.casid %t/a64.ll.cas.obj.casid
//
// .bss reserves 80 bytes without a file offset. The common symbol d
// records its size separately.
//
// RUN: llvm-readobj --sections --symbols %t/x64.bss.cas.obj | FileCheck %s
// RUN: llvm-readobj --sections --symbols %t/a64.bss.cas.obj | FileCheck %s
// CHECK:      Name: .text
// CHECK:      RawDataSize: 0x0
// CHECK:      Name: .data
// CHECK:      RawDataSize: 0x0
// CHECK:      Name: .bss
// CHECK:      RawDataSize: 0x50
// CHECK-NEXT: PointerToRawData: 0x0
// CHECK:      Name: d
// CHECK-NEXT: Value: 32
// CHECK-NEXT: Section: IMAGE_SYM_UNDEFINED (0)

//--- empty.s
//--- bss.s
	.bss
	.globl	b
b:
	.zero	64
	.lcomm	c, 16, 8
	.comm	d, 32, 4
//--- empty.ll
