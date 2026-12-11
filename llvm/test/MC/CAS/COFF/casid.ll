; REQUIRES: x86-registered-target
;
; llc stores COFF objects in CAS ID mode with -mccas-experimental-coff.
;
; RUN: rm -rf %t && mkdir -p %t
; RUN: llc -mtriple=x86_64-pc-windows-msvc -filetype=obj --cas-backend \
; RUN:   -mccas-experimental-coff --cas=%t/cas --mccas-casid %s -o %t/once.casid
; RUN: FileCheck %s --input-file=%t/once.casid
; CHECK: CASID:Jllvmcas://{{[0-9a-f]+}}
;
; The second emission after resetting the writer must produce the same CAS ID.
;
; RUN: llc -compile-twice -mtriple=x86_64-pc-windows-msvc -filetype=obj \
; RUN:   --cas-backend -mccas-experimental-coff --cas=%t/cas --mccas-casid %s \
; RUN:   -o %t/twice.casid
; RUN: diff %t/once.casid %t/twice.casid

declare void @g()

define void @f() {
  call void @g()
  ret void
}
