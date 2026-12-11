add_llvm_component_library(LLVMMCCAS
  MCCASDebugV1.cpp
  MCCASObjectV1.cpp
  MCCASObjectV1COFF.cpp
  MCCASObjectV1MachO.cpp
  MCCASSchemaPool.cpp
  ADDITIONAL_HEADER_DIRS
  ${LLVM_MAIN_INCLUDE_DIR}/llvm/MCCAS

  LINK_COMPONENTS
  Support
  BinaryFormat
  CAS
  DebugInfoCodeView
  DebugInfoDWARF
  MC
  TargetParser
  )
