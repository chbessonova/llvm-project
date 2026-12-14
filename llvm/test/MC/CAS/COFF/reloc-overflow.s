// REQUIRES: x86-registered-target
//
// At the overflow threshold, materialization restores the extra count record.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/native.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify %s -o %t/cas.obj
// RUN: cmp %t/native.obj %t/cas.obj
// RUN: llvm-readobj --sections %t/cas.obj | FileCheck %s
//
// CHECK:      Name: .data
// CHECK:      IMAGE_SCN_LNK_NRELOC_OVFL

	.data
	.rept	65535
	.quad	f
	.endr
