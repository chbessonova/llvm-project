// RUN: rm -rf %t && mkdir %t
// RUN: env LLVM_CACHE_CAS_PATH=%t/cas cache-build-session -v %clang-cache %clang_cl -### -c -- %s 2>&1 | FileCheck %s

// CHECK: note: setting LLVM_CACHE_BUILD_SESSION_ID=[[SESSION_ID:[0-9-]+]]
// CHECK: "-fdepscan-share-identifier" "[[SESSION_ID]]"

// The launcher enables MCCAS through clang-cl.
// RUN: env LLVM_CACHE_CAS_PATH=%t/cas %clang-cache %clang_cl \
// RUN:   --target=x86_64-pc-windows-msvc -### -c -- %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=MCCAS
// MCCAS: "-cc1"
// MCCAS-SAME: "-mno-incremental-linker-compatible"
// MCCAS-SAME: "-fcas-backend"
// MCCAS-SAME: "-mllvm" "-cas-friendly-debug-info"

// A cache hit materializes the object and records its MCCAS ID.
// RUN: export CLANG_CAS_BACKEND_SAVE_CASID_FILE=1
// RUN: export LLVM_CACHE_CAS_PATH=%t/cas
// RUN: %clang-cache %clang_cl --target=x86_64-pc-windows-msvc /c \
// RUN:   /clang:-Rcompile-job-cache /Fo%t/auto.obj -- %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CACHE-MISS
// RUN: mv %t/auto.obj %t/miss.obj
// RUN: %clang-cache %clang_cl --target=x86_64-pc-windows-msvc /c \
// RUN:   /clang:-Rcompile-job-cache /Fo%t/auto.obj -- %s 2>&1 \
// RUN:   | FileCheck %s --check-prefix=CACHE-HIT
// RUN: cmp %t/miss.obj %t/auto.obj
// RUN: test -s %t/auto.obj.casid
// CACHE-MISS: remark: compile job cache miss
// CACHE-HIT: remark: compile job cache hit

int f(void) { return 1; }
