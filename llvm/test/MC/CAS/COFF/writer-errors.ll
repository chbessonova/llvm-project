; REQUIRES: x86-registered-target
;
; Check the experimental gate, materialization, and timestamp diagnostics.
;
; RUN: rm -rf %t && mkdir -p %t
; RUN: not llc -mtriple=x86_64-pc-windows-msvc -filetype=obj --cas-backend \
; RUN:   --cas=%t/cas %s -o %t/x.obj 2>&1 | FileCheck %s --check-prefix=NOFORMAT
; RUN: not llc -mtriple=x86_64-pc-windows-msvc -filetype=obj --cas-backend \
; RUN:   -mccas-experimental-coff --cas=%t/cas %s -o %t/x.obj 2>&1 \
; RUN:   | FileCheck %s --check-prefix=NOWRITE
; RUN: not llc -mtriple=x86_64-pc-windows-msvc -filetype=obj --cas-backend \
; RUN:   --cas=%t/cas -incremental-linker-compatible %s -o %t/x.obj 2>&1 \
; RUN:   | FileCheck %s --check-prefix=TIMESTAMP
;
; NOFORMAT: error: MCCAS does not support the object format of x86_64-pc-windows-msvc
; NOFORMAT-NOT: error:
; NOWRITE: error: MCCAS does not support writing COFF objects yet
; NOWRITE-NOT: error:
; TIMESTAMP: error: the CAS backend does not support incremental-linker-compatible COFF objects, which contain a timestamp
; TIMESTAMP-NOT: error:

declare void @g()

define void @f() {
  call void @g()
  ret void
}
