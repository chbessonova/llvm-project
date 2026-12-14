// REQUIRES: x86-registered-target
//
// The two objects share the .rdata$c section node and the .text$f atom.
// EXTRA shifts g's symbol index, so the .text$f section nodes differ.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj --defsym EXTRA=0 \
// RUN:   %s -o %t/a.obj
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj --defsym EXTRA=1 \
// RUN:   %s -o %t/b.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file --defsym EXTRA=0 %s -o %t/a.cas.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file --defsym EXTRA=1 %s -o %t/b.cas.obj
// RUN: cmp %t/a.obj %t/a.cas.obj
// RUN: cmp %t/b.obj %t/b.cas.obj
// RUN: llvm-cas-dump --cas=%t/cas --casid-file %t/a.cas.obj.casid \
// RUN:   %t/b.cas.obj.casid | FileCheck %s
//
// The group lists .text, .data, .rdata$c and .text$f in order.
//
// CHECK:      CASID File Name: {{.*}}a.cas.obj.casid
// CHECK:          mc:section
// CHECK:          mc:section
// CHECK:          mc:section [[CONST:llvmcas://[0-9a-f]+]]
// CHECK:          mc:section [[CODE_SECTION:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:       mc:atom [[CODE_ATOM:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:         mc:data [[CODE:llvmcas://[0-9a-f]+]]
// CHECK:      CASID File Name: {{.*}}b.cas.obj.casid
// CHECK:          mc:section
// CHECK:          mc:section
// CHECK:          mc:section [[CONST]]
// CHECK-NOT:      mc:section [[CODE_SECTION]]
// CHECK:            mc:atom [[CODE_ATOM]]
// CHECK-NEXT:         mc:data [[CODE]]

	.data
	.if	EXTRA
	.globl	extra
extra:
	.long	1
	.endif
	.section	.rdata$c,"dr",discard,c
	.globl	c
c:
	.asciz	"a COMDAT constant"
	.section	.text$f,"xr",discard,f
	.globl	f
f:
	callq	g
	retq
