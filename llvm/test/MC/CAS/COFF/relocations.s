// REQUIRES: x86-registered-target, aarch64-registered-target
//
// Exercise the AMD64 and ARM64 COFF relocation types from assembler fixups.
// Moving .Lt and .Ls changes the in-place addends. The .text and .data atoms
// should be shared, with different mc:addends nodes. .Lt-16 changes from
// negative to positive to exercise the high bytes of the wider fields.
// SECTION and ARM64 branch addends stay fixed across both variants.
//
//
// RUN: rm -rf %t && split-file %s %t
//
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj --defsym PAD=8 \
// RUN:   %t/x64.s -o %t/x64.a.obj
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj \
// RUN:   --defsym PAD=223224 %t/x64.s -o %t/x64.b.obj
// RUN: llvm-readobj -r %t/x64.a.obj | FileCheck %s --check-prefix=X64
// RUN: llvm-readobj -r %t/x64.b.obj | FileCheck %s --check-prefix=X64
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file --defsym PAD=8 %t/x64.s -o %t/x64.a.cas.obj
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file --defsym PAD=223224 %t/x64.s \
// RUN:   -o %t/x64.b.cas.obj
// RUN: cmp %t/x64.a.obj %t/x64.a.cas.obj
// RUN: cmp %t/x64.b.obj %t/x64.b.cas.obj
// RUN: llvm-cas-dump --cas=%t/cas --casid-file %t/x64.a.cas.obj.casid \
// RUN:   %t/x64.b.cas.obj.casid | FileCheck %s
//
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj \
// RUN:   --defsym PAD=8 --defsym SPAD=8 %t/a64.s -o %t/a64.a.obj
// RUN: env -u LLVM_TEST_CAS_BACKEND llvm-mc -triple aarch64-pc-windows-msvc \
// RUN:   -filetype=obj \
// RUN:   --defsym PAD=223224 --defsym SPAD=2040 %t/a64.s -o %t/a64.b.obj
// RUN: llvm-readobj -r %t/a64.a.obj | FileCheck %s --check-prefix=A64
// RUN: llvm-readobj -r %t/a64.b.obj | FileCheck %s --check-prefix=A64
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file --defsym PAD=8 --defsym SPAD=8 %t/a64.s \
// RUN:   -o %t/a64.a.cas.obj
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-verify \
// RUN:   --mccas-emit-casid-file --defsym PAD=223224 --defsym SPAD=2040 \
// RUN:   %t/a64.s -o %t/a64.b.cas.obj
// RUN: cmp %t/a64.a.obj %t/a64.a.cas.obj
// RUN: cmp %t/a64.b.obj %t/a64.b.cas.obj
// RUN: llvm-cas-dump --cas=%t/cas --casid-file %t/a64.a.cas.obj.casid \
// RUN:   %t/a64.b.cas.obj.casid | FileCheck %s
//
// X64:      Section (1) .text {
// X64-NEXT:   0x1 IMAGE_REL_AMD64_REL32 .rdata
// X64-NEXT:   0x6 IMAGE_REL_AMD64_REL32 .rdata
// X64-NEXT:   0xD IMAGE_REL_AMD64_REL32 .rdata
// X64-NEXT:   0x13 IMAGE_REL_AMD64_REL32 .rdata
// X64-NEXT:   0x1C IMAGE_REL_AMD64_ADDR32 .rdata
// X64-NEXT:   0x22 IMAGE_REL_AMD64_ADDR64 .rdata
// X64-NEXT: }
// X64-NEXT: Section (2) .data {
// X64-NEXT:   0x0 IMAGE_REL_AMD64_ADDR32 .rdata
// X64-NEXT:   0x4 IMAGE_REL_AMD64_ADDR64 .rdata
// X64-NEXT:   0xC IMAGE_REL_AMD64_ADDR32NB .rdata
// X64-NEXT:   0x10 IMAGE_REL_AMD64_SECREL .rdata
// X64-NEXT:   0x14 IMAGE_REL_AMD64_SECTION .rdata
// X64-NEXT:   0x16 IMAGE_REL_AMD64_REL32 .rdata
// X64-NEXT: }
//
// A64:      Section (1) .text {
// A64-NEXT:   0x0 IMAGE_REL_ARM64_PAGEBASE_REL21 .rdata
// A64-NEXT:   0x4 IMAGE_REL_ARM64_PAGEOFFSET_12A .rdata
// A64-NEXT:   0x8 IMAGE_REL_ARM64_PAGEOFFSET_12L .rdata
// A64-NEXT:   0xC IMAGE_REL_ARM64_REL21 .rdata
// A64-NEXT:   0x10 IMAGE_REL_ARM64_BRANCH26 ext
// A64-NEXT:   0x14 IMAGE_REL_ARM64_BRANCH19 ext
// A64-NEXT:   0x18 IMAGE_REL_ARM64_BRANCH19 ext
// A64-NEXT:   0x1C IMAGE_REL_ARM64_BRANCH14 ext
// A64-NEXT:   0x20 IMAGE_REL_ARM64_SECREL_HIGH12A .rdata$s
// A64-NEXT:   0x24 IMAGE_REL_ARM64_SECREL_LOW12A .rdata$s
// A64-NEXT:   0x28 IMAGE_REL_ARM64_SECREL_LOW12L .rdata$s
// A64-NEXT: }
// A64-NEXT: Section (2) .data {
// A64-NEXT:   0x0 IMAGE_REL_ARM64_ADDR32 .rdata
// A64-NEXT:   0x4 IMAGE_REL_ARM64_ADDR64 .rdata
// A64-NEXT:   0xC IMAGE_REL_ARM64_ADDR32NB .rdata
// A64-NEXT:   0x10 IMAGE_REL_ARM64_SECREL .rdata
// A64-NEXT:   0x14 IMAGE_REL_ARM64_SECTION .rdata
// A64-NEXT:   0x16 IMAGE_REL_ARM64_REL32 .rdata
// A64-NEXT: }
//
// The first two section nodes are .text and .data.
//
// CHECK:      CASID File Name: {{.*}}.a.cas.obj.casid
// CHECK:          mc:section
// CHECK-NEXT:       mc:atom [[TEXT:llvmcas://[0-9a-f]+]]
// CHECK:            mc:addends [[TEXTADDENDS:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:     mc:section
// CHECK-NEXT:       mc:atom [[DATA:llvmcas://[0-9a-f]+]]
// CHECK:            mc:addends [[DATAADDENDS:llvmcas://[0-9a-f]+]]
// CHECK:      CASID File Name: {{.*}}.b.cas.obj.casid
// CHECK:          mc:section
// CHECK-NEXT:       mc:atom [[TEXT]]
// CHECK:            mc:addends
// CHECK-NOT:        [[TEXTADDENDS]]
// CHECK-NEXT:     mc:section
// CHECK-NEXT:       mc:atom [[DATA]]
// CHECK:            mc:addends
// CHECK-NOT:        [[DATAADDENDS]]
// CHECK-NEXT:     mc:section

//--- x64.s
	.text
f:
	callq	.Lt-16
	jmp	.Lt-16
	leaq	.Lt-16(%rip), %rax
	movl	$1, .Lt-16(%rip)
	movl	$.Lt-16, %eax
	movabsq	$.Lt-16, %rax
	retq
	.data
	.long	.Lt-16
	.quad	.Lt-16
	.rva	.Lt-16
	.secrel32	.Lt
	.secidx	.Lt
	.long	.Lt-16 - .
	.section	.rdata,"dr"
	.space	PAD
.Lt:
	.long	0

//--- a64.s
// The section-relative instructions refer to .Ls, which stays below 4 KB in
// its section: past that the writer would add a symbol for it.
	.text
f:
	adrp	x0, .Lt-16
	add	x0, x0, :lo12:.Lt-16
	ldr	x0, [x0, :lo12:.Lt-16]
	adr	x0, .Lt-16
	bl	ext
	b.eq	ext
	cbz	x0, ext
	tbz	x0, #0, ext
	add	x0, x0, :secrel_hi12:.Ls
	add	x0, x0, :secrel_lo12:.Ls
	ldr	x0, [x0, :secrel_lo12:.Ls]
	ret
	.data
	.word	.Lt-16
	.xword	.Lt-16
	.rva	.Lt-16
	.secrel32	.Lt
	.secidx	.Lt
	.word	.Lt-16 - .
	.section	.rdata,"dr"
	.space	PAD
.Lt:
	.xword	0
	.section	.rdata$s,"dr"
	.space	SPAD
.Ls:
	.xword	0
