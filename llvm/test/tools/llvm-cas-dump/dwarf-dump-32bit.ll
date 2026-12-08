; REQUIRES: ondisk_cas, x86-registered-target, aarch64-registered-target
;
; llvm-cas-dump takes the byte order and the address size from the triple, so
; --dwarf-dump also works for 32-bit MachO objects.
;
; RUN: rm -rf %t && mkdir -p %t
; RUN: llc -mtriple=i386-apple-macosx10.15.0 -cas-friendly-debug-info -O0 \
; RUN:   --filetype=obj --cas-backend --cas=%t/cas --mccas-casid \
; RUN:   -o %t/i386.casid %s
; RUN: llvm-cas-dump --cas=%t/cas --dwarf-sections-only --dwarf-dump \
; RUN:   --casid-file %t/i386.casid 2>&1 | FileCheck %s
; RUN: llc -mtriple=arm64_32-apple-watchos8.0 -cas-friendly-debug-info -O0 \
; RUN:   --filetype=obj --cas-backend --cas=%t/cas --mccas-casid \
; RUN:   -o %t/arm64_32.casid %s
; RUN: llvm-cas-dump --cas=%t/cas --dwarf-sections-only --dwarf-dump \
; RUN:   --casid-file %t/arm64_32.casid 2>&1 | FileCheck %s

; CHECK-NOT: {{[Ee]rror|warning}}
; CHECK: mc:debug_line_section
; CHECK: Line table prologue:
; CHECK: version: 4
; CHECK: file_names[ 1]:
; CHECK-NEXT: name: "test.c"
; CHECK: 0x0000000000000000 3 3 1 0 0 0 is_stmt prologue_end
; CHECK-NEXT: 0x{{[0-9a-f]+}} 3 3 1 0 0 0 is_stmt end_sequence
; CHECK-NOT: {{[Ee]rror|warning}}

define i32 @foo() !dbg !5 {
entry:
  ret i32 10, !dbg !9
}

!llvm.dbg.cu = !{!0}
!llvm.module.flags = !{!2, !3}

!0 = distinct !DICompileUnit(language: DW_LANG_C99, file: !1, producer: "some_clang", isOptimized: false, runtimeVersion: 0, emissionKind: FullDebug, splitDebugInlining: false, nameTableKind: None, sysroot: "/")
!1 = !DIFile(filename: "test.c", directory: "some_dir")
!2 = !{i32 7, !"Dwarf Version", i32 4}
!3 = !{i32 2, !"Debug Info Version", i32 3}
!5 = distinct !DISubprogram(name: "foo", scope: !1, file: !1, line: 2, type: !6, scopeLine: 2, spFlags: DISPFlagDefinition, unit: !0)
!6 = !DISubroutineType(types: !7)
!7 = !{!8}
!8 = !DIBasicType(name: "int", size: 32, encoding: DW_ATE_signed)
!9 = !DILocation(line: 3, column: 3, scope: !5)
