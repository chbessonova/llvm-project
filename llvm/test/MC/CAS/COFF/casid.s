// REQUIRES: x86-registered-target, aarch64-registered-target
//
// Use the same data to check CAS ID mode on x86_64 and AArch64.
//
// RUN: rm -rf %t && mkdir -p %t
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %s -o %t/x64.casid
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj -cas-backend \
// RUN:   -mccas-experimental-coff -cas=%t/cas --mccas-casid %s -o %t/a64.casid
// RUN: llvm-cas-dump --cas=%t/cas --casid-file %t/x64.casid %t/a64.casid \
// RUN:   | FileCheck %s
//
// Each initialized section uses one atom node and shares the empty padding.
// The .data relocations patch all 16 bytes, stored separately in mc:addends.
// Symbol records use mc:data_in_code. The string table splits at NUL bytes.
//
// CHECK:      CASID File Name: {{.*}}x64.casid
// CHECK-NEXT: mc:assembler
// CHECK-NEXT:   mc:header
// CHECK-NEXT:   mc:group
// CHECK-NEXT:     mc:section [[TEXT:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:       mc:atom
// CHECK-NEXT:         mc:data
// CHECK-NEXT:       mc:padding [[PAD:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:     mc:section
// CHECK-NEXT:       mc:atom [[DATA_ATOM:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:         mc:data [[DATA:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:       mc:padding [[PAD]]
// CHECK-NEXT:       mc:addends [[ADDENDS:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:     mc:section [[RDATA:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:       mc:atom
// CHECK-NEXT:         mc:data
// CHECK-NEXT:       mc:padding [[PAD]]
// CHECK-NEXT:   mc:data_in_code [[SYMS:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:   mc:symbol_table [[STRTAB:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:     mc:cstring
// CHECK-NEXT:     mc:cstring [[EMPTY:llvmcas://[0-9a-f]+]]
// CHECK-NEXT:     mc:cstring [[EMPTY]]
// CHECK-NEXT:     mc:cstring
// CHECK-NOT:  mc:
//
// The AArch64 object shares the .data atom and addends with x86_64.
// The .data section node carries the target-specific relocations.
//
// CHECK:      CASID File Name: {{.*}}a64.casid
// CHECK-NEXT: mc:assembler
// CHECK-NEXT:   mc:header
// CHECK-NEXT:   mc:group
// CHECK-NEXT:     mc:section [[TEXT]]
// CHECK-NEXT:       mc:atom
// CHECK-NEXT:         mc:data
// CHECK-NEXT:       mc:padding [[PAD]]
// CHECK-NEXT:     mc:section
// CHECK-NEXT:       mc:atom [[DATA_ATOM]]
// CHECK-NEXT:         mc:data [[DATA]]
// CHECK-NEXT:       mc:padding [[PAD]]
// CHECK-NEXT:       mc:addends [[ADDENDS]]
// CHECK-NEXT:     mc:section [[RDATA]]
// CHECK-NEXT:       mc:atom
// CHECK-NEXT:         mc:data
// CHECK-NEXT:       mc:padding [[PAD]]
// CHECK-NEXT:   mc:data_in_code [[SYMS]]
// CHECK-NEXT:   mc:symbol_table [[STRTAB]]

	.text
	.globl	f
f:
	.long	0
	.data
	.globl	data
data:
	.quad	f
	.quad	g
	.section	.rdata$long_section_name,"dr"
	.ascii	"the name of this section goes in the string table"
