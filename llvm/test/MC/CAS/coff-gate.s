// REQUIRES: x86-registered-target, aarch64-registered-target
//
// lit.local.cfg selects MCCAS for supported COFF targets. With COFF disabled
// or the environment flag unset, llvm-mc writes a normal object.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas=%t/cas \
// RUN:   --mccas-casid %s -o %t/x64.casid
// RUN: FileCheck %s --check-prefix=CASID < %t/x64.casid
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas=%t/cas \
// RUN:   --mccas-casid %s -o %t/a64.casid
// RUN: FileCheck %s --check-prefix=CASID < %t/a64.casid
//
// RUN: llvm-mc -mccas-experimental-coff=false -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj -cas=%t/cas --mccas-casid %s -o %t/x64.obj
// RUN: llvm-readobj --file-headers %t/x64.obj | FileCheck %s --check-prefix=X64
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj --mccas-casid %s -o %t/x64.native.obj
// RUN: cmp %t/x64.obj %t/x64.native.obj
// RUN: llvm-mc -mccas-experimental-coff=false -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj -cas=%t/cas --mccas-casid %s -o %t/a64.obj
// RUN: llvm-readobj --file-headers %t/a64.obj | FileCheck %s --check-prefix=A64
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj --mccas-casid %s -o %t/a64.native.obj
// RUN: cmp %t/a64.obj %t/a64.native.obj
//
// CASID: CASID:Jllvmcas://{{[0-9a-f]+}}
// X64: Format: COFF-x86-64
// A64: Format: COFF-ARM64

	.text
	.globl	f
f:
	nop
