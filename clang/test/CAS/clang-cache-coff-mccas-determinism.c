// REQUIRES: ondisk_cas, x86-registered-target, aarch64-registered-target
//
// Recompile the same cache key with replay disabled, then replay its object.
// Keep each output path fixed and suppress the CodeView command line, which
// can contain options that the cache key ignores.
//
// RUN: rm -rf %t
// RUN: split-file %s %t
//
// DEFINE: %{cache} = env LLVM_CACHE_CAS_PATH=%t/cas %clang-cache
// DEFINE: %{replay} = env LLVM_CACHE_CAS_PATH=%t/cas \
// DEFINE:   CLANG_CAS_BACKEND_SAVE_CASID_FILE=1 %clang-cache
// DEFINE: %{verify} = env LLVM_CACHE_CAS_PATH=%t/cas \
// DEFINE:   CLANG_CACHE_VERIFY_MCCAS=1 %clang-cache
// DEFINE: %{x64} = %clang --target=x86_64-pc-windows-msvc -c -g \
// DEFINE:   -gno-codeview-command-line %t/test.c -o %t/x64.obj -Rcompile-job-cache
// DEFINE: %{a64} = %clang --target=aarch64-w64-windows-gnu -c -g %t/test.c \
// DEFINE:   -o %t/a64.o -Rcompile-job-cache
// DEFINE: %{cl} = %clang_cl --target=x86_64-pc-windows-msvc /c /Z7 /Brepro \
// DEFINE:   /Fo%t/cl.obj /clang:-Rcompile-job-cache
//
// RUN: %{cache} %{x64} > %t/x64.log 2>&1
// RUN: mv %t/x64.obj %t/x64.miss.obj
// RUN: %{cache} %{x64} -Xclang -fcache-disable-replay >> %t/x64.log 2>&1
// RUN: mv %t/x64.obj %t/x64.recompiled.obj
// RUN: %{replay} %{x64} >> %t/x64.log 2>&1
// RUN: FileCheck %s --check-prefix=CASID --input-file=%t/x64.obj.casid
// RUN: mv %t/x64.obj %t/x64.replayed.obj
// RUN: %{verify} %{x64} >> %t/x64.log 2>&1
// RUN: FileCheck %s --check-prefix=CACHE --input-file=%t/x64.log
// RUN: diff %t/x64.miss.obj %t/x64.recompiled.obj
// RUN: diff %t/x64.miss.obj %t/x64.replayed.obj
// RUN: diff %t/x64.miss.obj %t/x64.obj
//
// RUN: %{cache} %{a64} > %t/a64.log 2>&1
// RUN: mv %t/a64.o %t/a64.miss.o
// RUN: %{cache} %{a64} -Xclang -fcache-disable-replay >> %t/a64.log 2>&1
// RUN: mv %t/a64.o %t/a64.recompiled.o
// RUN: %{replay} %{a64} >> %t/a64.log 2>&1
// RUN: FileCheck %s --check-prefix=CASID --input-file=%t/a64.o.casid
// RUN: mv %t/a64.o %t/a64.replayed.o
// RUN: %{verify} %{a64} >> %t/a64.log 2>&1
// RUN: FileCheck %s --check-prefix=CACHE --input-file=%t/a64.log
// RUN: diff %t/a64.miss.o %t/a64.recompiled.o
// RUN: diff %t/a64.miss.o %t/a64.replayed.o
// RUN: diff %t/a64.miss.o %t/a64.o
//
// clang-cl uses /Brepro to suppress the CodeView command line.
//
// RUN: %{cache} %{cl} -- %t/test.c > %t/cl.log 2>&1
// RUN: mv %t/cl.obj %t/cl.miss.obj
// RUN: %{cache} %{cl} -Xclang -fcache-disable-replay -- %t/test.c >> %t/cl.log 2>&1
// RUN: mv %t/cl.obj %t/cl.recompiled.obj
// RUN: %{replay} %{cl} -- %t/test.c >> %t/cl.log 2>&1
// RUN: FileCheck %s --check-prefix=CASID --input-file=%t/cl.obj.casid
// RUN: mv %t/cl.obj %t/cl.replayed.obj
// RUN: %{verify} %{cl} -- %t/test.c >> %t/cl.log 2>&1
// RUN: FileCheck %s --check-prefix=CACHE --input-file=%t/cl.log
// RUN: diff %t/cl.miss.obj %t/cl.recompiled.obj
// RUN: diff %t/cl.miss.obj %t/cl.replayed.obj
// RUN: diff %t/cl.miss.obj %t/cl.obj
//
// CACHE: remark: compile job cache miss for '[[KEY:llvmcas://[0-9a-f]+]]'
// CACHE: remark: compile job cache skipped for '[[KEY]]'
// CACHE: remark: compile job cache hit for '[[KEY]]'
// CACHE: remark: compile job cache miss for 'llvmcas://
// CASID: CASID:Jllvmcas://{{[0-9a-f]+}}

//--- test.c
int g = 1;
int main() { return g; }
