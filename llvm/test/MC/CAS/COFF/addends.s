// REQUIRES: x86-registered-target
//
// Moving .Lstr changes the in-place addends in .text and .data.
// Both builds should share the fragment nodes for those sections.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj --defsym PAD=1 \
// RUN:   %s -o %t/a.obj
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj --defsym PAD=9 \
// RUN:   %s -o %t/b.obj
// RUN: not cmp -s %t/a.obj %t/b.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file --defsym PAD=1 %s -o %t/a.cas.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file --defsym PAD=9 %s -o %t/b.cas.obj
// RUN: cmp %t/a.obj %t/a.cas.obj
// RUN: cmp %t/b.obj %t/b.cas.obj
// RUN: llvm-cas-dump --cas=%t/cas --casid-file %t/a.cas.obj.casid \
// RUN:   %t/b.cas.obj.casid | FileCheck %s
//
// CHECK:      CASID File Name: {{.*}}a.cas.obj.casid
// CHECK:          mc:section
// CHECK-NEXT:       mc:atom
// CHECK-NEXT:         mc:data [[TEXT:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:       mc:padding
// CHECK-NEXT:       mc:addends
// CHECK-NEXT:     mc:section
// CHECK-NEXT:       mc:atom
// CHECK-NEXT:         mc:data [[DATA:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:       mc:padding
// CHECK-NEXT:       mc:addends
// CHECK:      CASID File Name: {{.*}}b.cas.obj.casid
// CHECK:          mc:section
// CHECK-NEXT:       mc:atom
// CHECK-NEXT:         mc:data [[TEXT]]
// CHECK-NEXT:       mc:padding
// CHECK-NEXT:       mc:addends
// CHECK-NEXT:     mc:section
// CHECK-NEXT:       mc:atom
// CHECK-NEXT:         mc:data [[DATA]]
// CHECK-NEXT:       mc:padding
// CHECK-NEXT:       mc:addends

	.text
	.globl	f
f:
	leaq	.Lstr(%rip), %rax
	movq	.Lptr(%rip), %rcx
	retq
	.data
.Lptr:
	.long	0x12345678
	.quad	.Lstr
	.long	0x9abcdef0
	.section	.rdata,"dr"
	.space	PAD
.Lstr:
	.asciz	"hello"
