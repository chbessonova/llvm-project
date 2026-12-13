// REQUIRES: x86-registered-target, aarch64-registered-target
//
// MSVC targets write a COFF timestamp by default. /Brepro disables it.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: not %clang_cc1 -triple x86_64-pc-windows-msvc -emit-obj -fcas-backend \
// RUN:   -fcas-path %t/cas -mllvm -mccas-experimental-coff \
// RUN:   %s -o %t/a.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=INCR --implicit-check-not=error:
// RUN: not test -e %t/a.obj
// RUN: not %clang_cc1 -triple aarch64-w64-windows-gnu -emit-obj -fcas-backend \
// RUN:   -fcas-path %t/cas -mllvm -mccas-experimental-coff \
// RUN:   -mincremental-linker-compatible %s -o %t/a.obj 2>&1 \
// RUN:   | FileCheck %s --check-prefix=INCR --implicit-check-not=error:
// RUN: not test -e %t/a.obj
// RUN: not %clang_cl --target=x86_64-pc-windows-msvc /Brepro- /c \
// RUN:   -Xclang -fcas-backend -Xclang -fcas-path -Xclang %t/cas \
// RUN:   -mllvm -mccas-experimental-coff /Fo%t/a.obj -- %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=INCR --implicit-check-not=error:
// RUN: not test -e %t/a.obj
// RUN: %clang_cl --target=x86_64-pc-windows-msvc /Brepro /c \
// RUN:   -Xclang -fcas-backend -Xclang -fcas-path -Xclang %t/cas \
// RUN:   -mllvm -mccas-experimental-coff /Fo%t/a.obj -- %s 2>&1 | count 0
// RUN: test -s %t/a.obj
// RUN: %clang_cc1 -triple x86_64-w64-windows-gnu -emit-obj -fcas-backend \
// RUN:   -fcas-path %t/cas -mllvm -mccas-experimental-coff %s -o %t/gnu.obj \
// RUN:   2>&1 | count 0
// RUN: test -s %t/gnu.obj
//
// Syntax-only actions can ignore the default timestamp.
//
// RUN: %clang_cl --target=x86_64-pc-windows-msvc /Zs \
// RUN:   -Xclang -fcas-backend -Xclang -fcas-path -Xclang %t/cas -- %s 2>&1 \
// RUN:   | count 0
//
// The option has no effect on Mach-O.
//
// RUN: %clang_cc1 -triple arm64-apple-macosx14 -emit-obj -fcas-backend \
// RUN:   -fcas-path %t/cas -mincremental-linker-compatible \
// RUN:   %s -o %t/macho.o 2>&1 \
// RUN:   | count 0
//
// INCR: error: -fcas-backend is incompatible with
// INCR-SAME: '-mincremental-linker-compatible', which puts a timestamp in COFF
// INCR-SAME: objects; use '-mno-incremental-linker-compatible' ('/Brepro' with
// INCR-SAME: clang-cl)
//
// Diagnose a separate .dwo before the associated -split-dwarf-file name.
//
// RUN: not %clang_cc1 -triple x86_64-w64-windows-gnu -emit-obj -fcas-backend \
// RUN:   -fcas-path %t/cas -mllvm -mccas-experimental-coff \
// RUN:   -debug-info-kind=constructor -dwarf-version=5 \
// RUN:   -split-dwarf-file %t/a.dwo %s -o %t/a.o 2>&1 \
// RUN:   | FileCheck %s --check-prefix=SPLITFILE --implicit-check-not=error:
// RUN: not test -e %t/a.o
// RUN: not %clang_cc1 -triple arm64-apple-macosx14 -emit-obj -fcas-backend \
// RUN:   -fcas-path %t/cas -debug-info-kind=constructor -dwarf-version=5 \
// RUN:   -split-dwarf-file %t/a.dwo -split-dwarf-output %t/a.dwo %s \
// RUN:   -o %t/a.o 2>&1 \
// RUN:   | FileCheck %s --check-prefix=SPLITOUT --implicit-check-not=error:
// RUN: not test -e %t/a.o
// RUN: not test -e %t/a.dwo
// RUN: not %clang --target=x86_64-w64-windows-gnu -g -gsplit-dwarf -c \
// RUN:   -Xclang -fcas-backend -Xclang -fcas-path -Xclang %t/cas \
// RUN:   -mllvm -mccas-experimental-coff %s -o %t/a.o 2>&1 \
// RUN:   | FileCheck %s --check-prefix=SPLITOUT --implicit-check-not=error:
// RUN: not test -e %t/a.o
// RUN: not test -e %t/a.dwo
// RUN: not %clang --target=x86_64-w64-windows-gnu -g -gsplit-dwarf=single -c \
// RUN:   -Xclang -fcas-backend -Xclang -fcas-path -Xclang %t/cas \
// RUN:   -mllvm -mccas-experimental-coff %s -o %t/a.o 2>&1 \
// RUN:   | FileCheck %s --check-prefix=SPLITFILE --implicit-check-not=error:
// RUN: not test -e %t/a.o
// RUN: %clang_cc1 -triple x86_64-pc-windows-msvc -fsyntax-only -fcas-backend \
// RUN:   -fcas-path %t/cas -debug-info-kind=constructor -dwarf-version=5 \
// RUN:   -split-dwarf-file %t/a.dwo -split-dwarf-output %t/a.dwo %s 2>&1 \
// RUN:   | count 0
//
// SPLITFILE: error: -fcas-backend is incompatible with split DWARF
// SPLITFILE-SAME: ('-split-dwarf-file')
// SPLITOUT: error: -fcas-backend is incompatible with split DWARF
// SPLITOUT-SAME: ('-split-dwarf-output')
//
// An unsupported format gets the target error even with split DWARF.
// RUN: not %clang_cc1 -triple x86_64-unknown-linux-gnu -emit-obj \
// RUN:   -fcas-backend -fcas-path %t/cas -debug-info-kind=constructor \
// RUN:   -dwarf-version=5 \
// RUN:   -split-dwarf-file %t/a.dwo %s -o %t/a.o 2>&1 \
// RUN:   | FileCheck %s --check-prefix=ELF --implicit-check-not=error:
// RUN: not test -e %t/a.o
// ELF: error: -fcas-backend is incompatible with target
// ELF-SAME: 'x86_64-unknown-linux-gnu'

int f(void) { return 0; }
