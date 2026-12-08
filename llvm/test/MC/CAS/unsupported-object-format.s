// REQUIRES: x86-registered-target
//
// The CAS backend supports only MachO. Asking for it on another object format
// is an error, not a crash. That includes COFF with the hidden
// -mccas-experimental-coff option, which lets LLVM_TEST_CAS_BACKEND (set by
// lit.local.cfg) pick the CAS backend for COFF.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: not llvm-mc -triple x86_64-linux-gnu -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas %s -o %t/elf.o 2>&1 | FileCheck %s -DFORMAT=linux-gnu
// RUN: not llvm-mc -triple x86_64-windows-msvc -filetype=obj -cas-backend \
// RUN:   -cas=%t/cas %s -o %t/coff.obj 2>&1 \
// RUN:   | FileCheck %s -DFORMAT=windows-msvc
// RUN: not llvm-mc -triple x86_64-windows-msvc -filetype=obj \
// RUN:   -mccas-experimental-coff -cas=%t/cas %s -o %t/coff.obj 2>&1 \
// RUN:   | FileCheck %s -DFORMAT=windows-msvc
//
// CHECK: error: the CAS backend does not support the object format of x86_64-{{.*}}[[FORMAT]]

  nop
