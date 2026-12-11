// REQUIRES: x86-registered-target
//
// For llvm-mc, -split-dwarf-file requests a separate output file.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: not llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas -split-dwarf-file %t/coff.dwo %s -o %t/coff.obj 2>&1 \
// RUN:   | FileCheck %s
// RUN: not llvm-mc -triple x86_64-apple-macosx -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas -split-dwarf-file %t/macho.dwo %s -o %t/macho.o 2>&1 \
// RUN:   | FileCheck %s
//
// CHECK: error: the CAS backend does not support writing split DWARF to a separate file
// CHECK-NOT: error:

	.text
	.globl	f
f:
	nop
