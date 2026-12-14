// REQUIRES: x86-registered-target, aarch64-registered-target
//
// Keep the COFF baseline on the normal writer and explicitly enable MCCAS
// for the miss and hit. On a hit, MCCAS replay writes a CAS ID sidecar.
//
// CodeView records the output path and command line. Reuse the path and omit
// the command line so the objects can be compared byte for byte.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: export LLVM_CACHE_CAS_PATH=%t/cas
// RUN: export CLANG_CACHE_DISABLE_MCCAS=1
// RUN: export CLANG_CAS_BACKEND_SAVE_CASID_FILE=1
// RUN: %clang-cache %clang \
// RUN:   --target=x86_64-pc-windows-msvc -c -g -gno-codeview-command-line \
// RUN:   %s -o %t/x64.obj
// RUN: not test -e %t/x64.obj.casid
// RUN: mv %t/x64.obj %t/x64.native.obj
// RUN: %clang-cache %clang \
// RUN:   --target=x86_64-pc-windows-msvc -c -g -gno-codeview-command-line \
// RUN:   -Xclang -fcas-backend -mllvm -mccas-experimental-coff \
// RUN:   -Rcompile-job-cache %s -o %t/x64.obj \
// RUN:   2>&1 | FileCheck %s --check-prefix=CACHE-MISS
// RUN: not test -e %t/x64.obj.casid
// RUN: mv %t/x64.obj %t/x64.miss.obj
// RUN: %clang-cache %clang \
// RUN:   --target=x86_64-pc-windows-msvc -c -g -gno-codeview-command-line \
// RUN:   -Xclang -fcas-backend -mllvm -mccas-experimental-coff \
// RUN:   -Rcompile-job-cache %s -o %t/x64.obj \
// RUN:   2>&1 | FileCheck %s --check-prefix=CACHE-HIT
// RUN: cmp %t/x64.native.obj %t/x64.miss.obj
// RUN: cmp %t/x64.native.obj %t/x64.obj
// RUN: test -s %t/x64.obj.casid
// RUN: llvm-objdump -h %t/x64.obj | FileCheck %s --check-prefix=X64
//
// AArch64, with DWARF (MinGW).
//
// RUN: %clang-cache %clang \
// RUN:   --target=aarch64-w64-windows-gnu -c -g %s -o %t/a64.o
// RUN: not test -e %t/a64.o.casid
// RUN: mv %t/a64.o %t/a64.native.o
// RUN: %clang-cache %clang \
// RUN:   --target=aarch64-w64-windows-gnu -c -g -Xclang -fcas-backend \
// RUN:   -mllvm -mccas-experimental-coff -Rcompile-job-cache %s -o %t/a64.o \
// RUN:   2>&1 | FileCheck %s --check-prefix=CACHE-MISS
// RUN: not test -e %t/a64.o.casid
// RUN: mv %t/a64.o %t/a64.miss.o
// RUN: %clang-cache %clang \
// RUN:   --target=aarch64-w64-windows-gnu -c -g -Xclang -fcas-backend \
// RUN:   -mllvm -mccas-experimental-coff -Rcompile-job-cache %s -o %t/a64.o \
// RUN:   2>&1 | FileCheck %s --check-prefix=CACHE-HIT
// RUN: cmp %t/a64.native.o %t/a64.miss.o
// RUN: cmp %t/a64.native.o %t/a64.o
// RUN: test -s %t/a64.o.casid
// RUN: llvm-objdump -h %t/a64.o | FileCheck %s --check-prefix=A64
//
// CACHE-MISS: remark: compile job cache miss
// CACHE-HIT: remark: compile job cache hit
//
// X64: .text
// X64: .debug$S
// X64: .debug$T
// A64: .text
// A64: .debug_info
// A64: .debug_line

int g = 1;
int f(int x) { return x + g; }
