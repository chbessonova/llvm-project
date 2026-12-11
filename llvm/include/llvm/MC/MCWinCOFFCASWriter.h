//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file declares WinCOFFCASWriter, the COFF object writer of the CAS
/// backend.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_MC_MCWINCOFFCASWRITER_H
#define LLVM_MC_MCWINCOFFCASWRITER_H

#include "llvm/MC/MCCASObjectWriter.h"
#include "llvm/MC/MCWinCOFFObjectWriter.h"
#include <cstdint>
#include <memory>
#include <optional>

namespace llvm {

// MCCASObjectWriter comes first so that its internal buffer exists before
// WinCOFFObjectWriter is handed the stream that writes into it.
class WinCOFFCASWriter : public MCCASObjectWriter, public WinCOFFObjectWriter {
public:
  WinCOFFCASWriter(std::unique_ptr<MCWinCOFFObjectTargetWriter> MOTW,
                   const Triple &TT, cas::ObjectStore &CAS, CASBackendMode Mode,
                   raw_pwrite_stream &OS,
                   std::unique_ptr<mccasformats::MCCASSchema> Schema,
                   std::optional<MCTargetOptions::ResultCallBackTy> CallBack,
                   raw_pwrite_stream *CasIDOS = nullptr);

  void reset() override;
  uint64_t writeObject() override;

  // MCCASObjectWriter.
  void casPrepare(MCAssembler &Asm) override;
  void casWriteHeader(MCAssembler &Asm) override { writeHeader(); }
  void casWriteSectionData(MCAssembler &Asm) override { writeSections(); }
  /// Actually writes nothing: casWriteSectionData() writes the relocations.
  void casWriteRelocations(MCAssembler &Asm) override {}
  /// The symbol table.
  void casWriteLinkEdit(MCAssembler &Asm) override { writeSymbols(); }
  void casWriteStringTable(MCAssembler &Asm) override { writeStringTable(); }
  uint64_t casGetPaddingSize(const MCAssembler &Asm,
                             const MCSection *Sec) const override {
    return 0;
  }
  /// The words are VirtualAddress, SymbolTableIndex and Type.
  void casForEachRelocation(
      const MCSection &Sec,
      function_ref<void(const MCFragment *, const MCCASRelocation &)> Callback)
      override;
};

std::unique_ptr<MCObjectWriter> createWinCOFFCASWriter(
    std::unique_ptr<MCWinCOFFObjectTargetWriter> MOTW, const Triple &TT,
    cas::ObjectStore &CAS, CASBackendMode Mode, raw_pwrite_stream &OS,
    std::unique_ptr<mccasformats::MCCASSchema> Schema,
    std::optional<MCTargetOptions::ResultCallBackTy> CallBack = std::nullopt,
    raw_pwrite_stream *CasIDOS = nullptr);

} // end namespace llvm

#endif // LLVM_MC_MCWINCOFFCASWRITER_H
