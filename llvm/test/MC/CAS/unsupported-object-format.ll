; REQUIRES: x86-registered-target
;
; The CAS backend has writers for MachO and COFF. Asking llc for it on another
; object format is an error, not a crash.
;
; RUN: rm -rf %t && mkdir -p %t
; RUN: not llc -mtriple=x86_64-linux-gnu -filetype=obj --cas-backend \
; RUN:   --cas=%t/cas %s -o %t/elf.o 2>&1 | FileCheck %s -DFORMAT=linux-gnu
;
; CHECK: error: the CAS backend does not support the object format of x86_64-{{.*}}[[FORMAT]]

define void @f() {
  ret void
}
