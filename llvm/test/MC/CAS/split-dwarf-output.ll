; REQUIRES: x86-registered-target
;
; Check that llc rejects -split-dwarf-output with the CAS backend.
;
; RUN: rm -rf %t && mkdir -p %t
; RUN: not llc -mtriple=x86_64-pc-windows-msvc -filetype=obj --cas-backend \
; RUN:   --cas=%t/cas -split-dwarf-file=coff.dwo \
; RUN:   -split-dwarf-output=%t/coff.dwo %s -o %t/coff.obj 2>&1 | FileCheck %s
; RUN: not llc -mtriple=x86_64-apple-macosx -filetype=obj --cas-backend \
; RUN:   --cas=%t/cas -split-dwarf-file=macho.dwo \
; RUN:   -split-dwarf-output=%t/macho.dwo %s -o %t/macho.o 2>&1 | FileCheck %s
;
; CHECK: error: the CAS backend does not support writing split DWARF to a separate file
; CHECK-NOT: error:
;
; llc still accepts -split-dwarf-file by itself.
;
; RUN: llc -mtriple=x86_64-apple-macosx -filetype=obj --cas-backend \
; RUN:   --cas=%t/cas -split-dwarf-file=macho.dwo %s -o %t/macho.o

define void @f() {
  ret void
}
