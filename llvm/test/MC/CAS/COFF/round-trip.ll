; REQUIRES: x86-registered-target, aarch64-registered-target
;
; llc with the CAS backend writes the same COFF object as the native writer.
;
; RUN: rm -rf %t && mkdir -p %t
; RUN: env -u LLVM_TEST_CAS_BACKEND llc -mtriple=x86_64-pc-windows-msvc \
; RUN:   -filetype=obj %s -o %t/x64.obj
; RUN: llc -mtriple=x86_64-pc-windows-msvc -filetype=obj --cas-backend \
; RUN:   -mccas-experimental-coff --cas=%t/cas %s -o %t/x64.cas.obj
; RUN: cmp %t/x64.obj %t/x64.cas.obj
; RUN: env -u LLVM_TEST_CAS_BACKEND llc -mtriple=aarch64-pc-windows-msvc \
; RUN:   -filetype=obj %s -o %t/a64.obj
; RUN: llc -mtriple=aarch64-pc-windows-msvc -filetype=obj --cas-backend \
; RUN:   -mccas-experimental-coff --cas=%t/cas %s -o %t/a64.cas.obj
; RUN: cmp %t/a64.obj %t/a64.cas.obj

@global = global i32 0
@ptr = global ptr @global

declare void @g()

define i32 @f() {
  call void @g()
  %v = load i32, ptr @global
  ret i32 %v
}
