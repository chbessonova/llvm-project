// REQUIRES: x86-registered-target, aarch64-registered-target
//
// Disable MSVC's default object timestamp for byte-for-byte comparisons.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: %clang_cc1 -triple x86_64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible %s -o %t/x64.obj
// RUN: %clang_cc1 -triple x86_64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible -fcas-backend -fcas-path %t/cas \
// RUN:   -fcas-backend-mode=native -fcas-emit-casid-file \
// RUN:   -mllvm -mccas-experimental-coff %s -o %t/x64.native.obj
// RUN: %clang_cc1 -triple x86_64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible -fcas-backend -fcas-path %t/cas \
// RUN:   -fcas-backend-mode=verify -fcas-emit-casid-file \
// RUN:   -mllvm -mccas-experimental-coff %s -o %t/x64.verify.obj
// RUN: %clang_cc1 -triple x86_64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible -fcas-backend -fcas-path %t/cas \
// RUN:   -fcas-backend-mode=casid -mllvm -mccas-experimental-coff %s \
// RUN:   -o %t/x64.casid
// RUN: cmp %t/x64.obj %t/x64.native.obj
// RUN: cmp %t/x64.obj %t/x64.verify.obj
// RUN: cmp %t/x64.casid %t/x64.native.obj.casid
// RUN: cmp %t/x64.casid %t/x64.verify.obj.casid
//
// RUN: %clang_cc1 -triple aarch64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible %s -o %t/a64.obj
// RUN: %clang_cc1 -triple aarch64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible -fcas-backend -fcas-path %t/cas \
// RUN:   -fcas-backend-mode=native -fcas-emit-casid-file \
// RUN:   -mllvm -mccas-experimental-coff %s -o %t/a64.native.obj
// RUN: %clang_cc1 -triple aarch64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible -fcas-backend -fcas-path %t/cas \
// RUN:   -fcas-backend-mode=verify -fcas-emit-casid-file \
// RUN:   -mllvm -mccas-experimental-coff %s -o %t/a64.verify.obj
// RUN: %clang_cc1 -triple aarch64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible -fcas-backend -fcas-path %t/cas \
// RUN:   -fcas-backend-mode=casid -mllvm -mccas-experimental-coff %s \
// RUN:   -o %t/a64.casid
// RUN: cmp %t/a64.obj %t/a64.native.obj
// RUN: cmp %t/a64.obj %t/a64.verify.obj
// RUN: cmp %t/a64.casid %t/a64.native.obj.casid
// RUN: cmp %t/a64.casid %t/a64.verify.obj.casid
//
// Through the driver, with CodeView debug info. CodeView records the output
// path and the command line, so both write the same path and leave the command
// line out.
//
// RUN: %clang --target=x86_64-pc-windows-msvc -c -g -gcodeview \
// RUN:   -gno-codeview-command-line -mno-incremental-linker-compatible %s \
// RUN:   -o %t/drv.obj
// RUN: mv %t/drv.obj %t/drv.native.obj
// RUN: %clang --target=x86_64-pc-windows-msvc -c -g -gcodeview \
// RUN:   -gno-codeview-command-line -mno-incremental-linker-compatible \
// RUN:   -Xclang -fcas-backend -Xclang -fcas-path -Xclang %t/cas \
// RUN:   -Xclang -fcas-backend-mode=verify -mllvm -mccas-experimental-coff %s \
// RUN:   -o %t/drv.obj
// RUN: cmp %t/drv.native.obj %t/drv.obj
//
// The backend checks the experimental COFF flag and architecture.
//
// RUN: not %clang_cc1 -triple x86_64-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible -fcas-backend -fcas-path %t/cas \
// RUN:   %s -o %t/x.obj 2>&1 | FileCheck %s --check-prefix=NOSWITCH
// RUN: not test -e %t/x.obj
// RUN: not %clang_cc1 -triple i686-pc-windows-msvc -emit-obj \
// RUN:   -mno-incremental-linker-compatible -fcas-backend -fcas-path %t/cas \
// RUN:   -mllvm -mccas-experimental-coff %s -o %t/x86.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=UNSUPPORTED-ARCH
// RUN: not test -e %t/x86.obj
//
// NOSWITCH: error: MCCAS does not support the object format of
// NOSWITCH-SAME: x86_64-pc-windows-msvc
// UNSUPPORTED-ARCH: error: MCCAS does not support the object format of
// UNSUPPORTED-ARCH-SAME: i686-pc-windows-msvc

int g = 1;
int *p = &g;
int f(int x) { return x + g + *p; }
