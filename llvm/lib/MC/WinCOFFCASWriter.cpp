//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file implements WinCOFFCASWriter, the COFF object writer of the CAS
/// backend.
///
//===----------------------------------------------------------------------===//

#include "llvm/BinaryFormat/COFF.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCWinCOFFCASWriter.h"
#include <cassert>

using namespace llvm;

WinCOFFCASWriter::WinCOFFCASWriter(
    std::unique_ptr<MCWinCOFFObjectTargetWriter> MOTW, const Triple &TT,
    cas::ObjectStore &CAS, CASBackendMode Mode, raw_pwrite_stream &OS,
    std::unique_ptr<mccasformats::MCCASSchema> Schema,
    std::optional<MCTargetOptions::ResultCallBackTy> CallBack,
    raw_pwrite_stream *CasIDOS)
    : MCCASObjectWriter(TT, CAS, Mode, OS, std::move(Schema), CallBack,
                        CasIDOS),
      WinCOFFObjectWriter(std::move(MOTW), getInternalOS()) {
  assert(TT.isOSBinFormatCOFF() && "not a COFF target");
}

void WinCOFFCASWriter::reset() {
  WinCOFFObjectWriter::reset();
  // The file offsets of the next object start at the stream position.
  resetInternalBuffer();
}

uint64_t WinCOFFCASWriter::writeObject() {
  if (getContext().hadError())
    return 0;
  // The timestamp would make the object depend on when it was built.
  if (isIncrementalLinkerCompatible()) {
    getContext().reportError(
        SMLoc(), "the CAS backend does not support incremental-linker-"
                 "compatible COFF objects, which contain a timestamp");
    return 0;
  }
  return emitCASObject(*Asm, getContext());
}

void WinCOFFCASWriter::casPrepare(MCAssembler &Asm) {
  // The file offsets start at the stream position.
  assert(getInternalOS().tell() == 0 && "the object must start the buffer");
  prepareObject();
  computeSectionChecksums();
}

void WinCOFFCASWriter::casForEachRelocation(
    const MCSection &Sec,
    function_ref<void(const MCFragment *, const MCCASRelocation &)> Callback) {
  // COFF has no atoms, so its relocations have no fragment.
  forEachRelocation(Sec, [&](const COFF::relocation &R) {
    Callback(nullptr,
             MCCASRelocation{{R.VirtualAddress, R.SymbolTableIndex, R.Type}});
  });
}

std::unique_ptr<MCObjectWriter> llvm::createWinCOFFCASWriter(
    std::unique_ptr<MCWinCOFFObjectTargetWriter> MOTW, const Triple &TT,
    cas::ObjectStore &CAS, CASBackendMode Mode, raw_pwrite_stream &OS,
    std::unique_ptr<mccasformats::MCCASSchema> Schema,
    std::optional<MCTargetOptions::ResultCallBackTy> CallBack,
    raw_pwrite_stream *CasIDOS) {
  return std::make_unique<WinCOFFCASWriter>(
      std::move(MOTW), TT, CAS, Mode, OS, std::move(Schema), CallBack, CasIDOS);
}
