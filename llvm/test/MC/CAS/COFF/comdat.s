// REQUIRES: x86-registered-target, aarch64-registered-target
//
// WinCOFFWriter numbers associative sections last. The data and relocation of
// .rdata$assoc (section 11) come 18 bytes before .rdata$later (section 10).
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/x64.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify %s \
// RUN:   -o %t/x64.cas.obj
// RUN: cmp %t/x64.obj %t/x64.cas.obj
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t/a64.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify %s \
// RUN:   -o %t/a64.cas.obj
// RUN: cmp %t/a64.obj %t/a64.cas.obj
// RUN: llvm-readobj --sections --symbols %t/x64.cas.obj \
// RUN:   | FileCheck %s --check-prefixes=ORDER,SELECT
// RUN: llvm-readobj --sections --symbols %t/a64.cas.obj \
// RUN:   | FileCheck %s --check-prefixes=ORDER,SELECT
//
// ORDER:      Number: 10
// ORDER-NEXT: Name: .rdata$later
// ORDER-NOT:  Number:
// ORDER:      PointerToRawData: 0x[[#%X,LATER:]]
// ORDER:      Number: 11
// ORDER-NEXT: Name: .rdata$assoc
// ORDER-NOT:  Number:
// ORDER:      PointerToRawData: 0x[[#%X,LATER - 18]]
//
// SELECT: Name: .text$any
// SELECT: Section: .text$any ([[#PARENT:]])
// SELECT: Selection: Any
// SELECT: Name: .text$nodup
// SELECT: Selection: NoDuplicates
// SELECT: Name: .text$size
// SELECT: Selection: SameSize
// SELECT: Name: .text$contents
// SELECT: Selection: ExactMatch
// SELECT: Name: .text$largest
// SELECT: Selection: Largest
// SELECT: Name: .text$newest
// SELECT: Selection: Newest
// SELECT: Name: .rdata$assoc
// SELECT: Selection: Associative
// SELECT-NEXT: AssocSection: .text$any ([[#PARENT]])

	.text
	.globl	main
main:
	.long	0
	.section	.text$any,"xr",discard,f_any
	.globl	f_any
f_any:
	.quad	f_any
	.section	.text$nodup,"xr",one_only,f_nodup
	.globl	f_nodup
f_nodup:
	.long	1
	.section	.text$size,"xr",same_size,f_size
	.globl	f_size
f_size:
	.long	2
	.section	.text$contents,"xr",same_contents,f_contents
	.globl	f_contents
f_contents:
	.long	3
	.section	.text$largest,"xr",largest,f_largest
	.globl	f_largest
f_largest:
	.long	4
	.section	.text$newest,"xr",newest,f_newest
	.globl	f_newest
f_newest:
	.long	5
	.section	.rdata$assoc,"dr",associative,f_any
	.quad	f_any
	.section	.rdata$later,"dr"
	.long	6
