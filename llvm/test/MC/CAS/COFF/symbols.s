// REQUIRES: x86-registered-target, aarch64-registered-target
//
// Exercise COFF weak aliases and the symbol indices in .llvm_addrsig,
// .llvm.call-graph-profile and .gfids$y.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/x64.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %s -o %t/x64.cas.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %s -o %t/x64.casid
// RUN: cmp %t/x64.obj %t/x64.cas.obj
// RUN: cmp %t/x64.casid %t/x64.cas.obj.casid
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/a64.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file %s -o %t/a64.cas.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %s -o %t/a64.casid
// RUN: cmp %t/a64.obj %t/a64.cas.obj
// RUN: cmp %t/a64.casid %t/a64.cas.obj.casid
//
// RUN: llvm-readobj --syms --addrsig --cg-profile -x '.gfids$y' %t/x64.cas.obj \
// RUN:   | FileCheck %s
// RUN: llvm-readobj --syms --addrsig --cg-profile -x '.gfids$y' %t/a64.cas.obj \
// RUN:   | FileCheck %s
//
// CHECK:      Name: wd
// CHECK:      StorageClass: WeakExternal
// CHECK-NEXT: AuxSymbolCount: 1
// CHECK-NEXT: AuxWeakExternal {
// CHECK-NEXT:   Linked: .weak.wd.default.f
// CHECK-NEXT:   Search: Alias
// CHECK:      Name: .weak.wd.default.f
// CHECK-NEXT: Value: 8
// CHECK-NEXT: Section: .text (1)
// CHECK:      Name: wu
// CHECK:      StorageClass: WeakExternal
// CHECK-NEXT: AuxSymbolCount: 1
// CHECK-NEXT: AuxWeakExternal {
// CHECK-NEXT:   Linked: .weak.wu.default.f
// CHECK-NEXT:   Search: Alias
// CHECK:      Name: .weak.wu.default.f
// CHECK-NEXT: Value: 0
// CHECK-NEXT: Section: IMAGE_SYM_ABSOLUTE (-1)
// CHECK:      Hex dump of section '.gfids$y':
// CHECK-NEXT: 0x00000000 0c000000 0d000000
// CHECK:      CGProfile [
// CHECK-NEXT:   CGProfileEntry {
// CHECK-NEXT:     From: f (12)
// CHECK-NEXT:     To: g (13)
// CHECK-NEXT:     Weight: 32
// CHECK-NEXT:   }
// CHECK-NEXT:   CGProfileEntry {
// CHECK-NEXT:     From: g (13)
// CHECK-NEXT:     To: wu (17)
// CHECK-NEXT:     Weight: 10
// CHECK-NEXT:   }
// CHECK-NEXT: ]
// CHECK:      Addrsig [
// CHECK-NEXT:   Sym: g (13)
// CHECK-NEXT:   Sym: wd (14)
// CHECK-NEXT: ]

	.text
	.globl	f
f:
	.long	0
	.globl	g
g:
	.long	0
	.weak	wd
wd:
	.long	0
	.weak	wu
	.long	wu

	.section	.gfids$y,"dr"
	.symidx	f
	.symidx	g

	.addrsig
	.addrsig_sym	g
	.addrsig_sym	wd

	.cg_profile	f, g, 32
	.cg_profile	g, wu, 10
