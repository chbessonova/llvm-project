// REQUIRES: x86-registered-target, aarch64-registered-target
//
// Check the COFF flag and architecture gate.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: not llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas --mccas-verify %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=NOFORMAT -DTRIPLE=x86_64-pc-windows-msvc
// RUN: not llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas --mccas-native %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=NOFORMAT -DTRIPLE=x86_64-pc-windows-msvc
// RUN: not llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas --mccas-casid %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=NOFORMAT -DTRIPLE=x86_64-pc-windows-msvc
// RUN: not llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas --mccas-verify %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=NOFORMAT -DTRIPLE=aarch64-pc-windows-msvc
// RUN: not llvm-mc -triple i686-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=NOFORMAT -DTRIPLE=i686-pc-windows-msvc
// RUN: not llvm-mc -triple arm64ec-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=NOFORMAT -DTRIPLE=arm64ec-pc-windows-msvc
//
// NOFORMAT: error: MCCAS does not support the object format of [[TRIPLE]]
// NOFORMAT-NOT: error:
//
// Object output requires materialization, including under lit's default backend.
//
// RUN: not llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-native %s -o %t/x.obj \
// RUN:   2>&1 | FileCheck %s --check-prefix=NOWRITE
// RUN: not llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj \
// RUN:   -mccas-experimental-coff -cas=%t/cas %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=NOWRITE
//
// NOWRITE: error: MCCAS does not support writing COFF objects yet
// NOWRITE-NOT: error:
//
// The timestamp check runs before the format handler lookup.
//
// RUN: not llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas -incremental-linker-compatible %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=TIMESTAMP
// RUN: not llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas -incremental-linker-compatible %s -o %t/x.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=TIMESTAMP
//
// TIMESTAMP: error: the CAS backend does not support incremental-linker-compatible COFF objects, which contain a timestamp
// TIMESTAMP-NOT: error:

	.text
	.globl	f
f:
	nop
