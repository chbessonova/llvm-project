// REQUIRES: x86-registered-target
//
// The 65,280 sections exceed normal COFF's limit by one, forcing BigObj.
// The .text relocation targets the last section's symbol.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/a.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %s -o %t/a.cas.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %s -o %t/a.casid
// RUN: cmp %t/a.obj %t/a.cas.obj
// RUN: cmp %t/a.casid %t/a.cas.obj.casid
// RUN: llvm-readobj -h -r %t/a.cas.obj | FileCheck %s
//
// CHECK:      ImageFileHeader {
// CHECK-NEXT:   Machine: IMAGE_FILE_MACHINE_AMD64
// CHECK-NEXT:   SectionCount: 65280
// CHECK:        SymbolCount: 130560
// CHECK:      Section (1) .text {
// CHECK-NEXT:   0x0 IMAGE_REL_AMD64_ADDR64 .data$last (130558)
// CHECK-NEXT: }

	.text
	.quad	.Llast
	.rept	65276
	.section	.data$d,"dw",unique,\+
	.short	\+
	.endr
	.section	.data$last,"dw"
	.long	0
.Llast:
	.long	1
