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
// Reject explicit relocation modes other than Section.
//
// RUN: not llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid \
// RUN:   -mc-cas-reloc-encode-in=Atom %s -o %t/x.obj 2>&1 | FileCheck %s \
// RUN:   --check-prefix=RELOC-MODE -DTRIPLE=x86_64-pc-windows-msvc
// RUN: not llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-native \
// RUN:   -mc-cas-reloc-encode-in=CompileUnit %s -o %t/x.obj 2>&1 | FileCheck %s \
// RUN:   --check-prefix=RELOC-MODE -DTRIPLE=aarch64-pc-windows-msvc
//
// RELOC-MODE: error: unsupported -mc-cas-reloc-encode-in value for [[TRIPLE]]
// RELOC-MODE-NOT: error:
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
