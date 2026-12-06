//===- lib/MC/MachOCASWriter.cpp - Mach-O CAS File Writer -----------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "llvm/BinaryFormat/MachO.h"
#include "llvm/CAS/ObjectStore.h"
#include "llvm/MC/MCAsmBackend.h"
#include "llvm/MC/MCAssembler.h"
#include "llvm/MC/MCContext.h"
#include "llvm/MC/MCExpr.h"
#include "llvm/MC/MCMachOCASWriter.h"
#include "llvm/MC/MCObjectWriter.h"
#include "llvm/MC/MCSection.h"
#include "llvm/MC/MCSymbol.h"
#include "llvm/MC/MCValue.h"
#include "llvm/Support/Debug.h"
#include "llvm/Support/raw_ostream.h"
#include <memory>

using namespace llvm;
using namespace llvm::cas;

#define DEBUG_TYPE "mc"

MachOCASWriter::MachOCASWriter(
    std::unique_ptr<MCMachObjectTargetWriter> MOTW, const Triple &TT,
    cas::ObjectStore &CAS, CASBackendMode Mode, raw_pwrite_stream &OS,
    bool IsLittleEndian, std::unique_ptr<mccasformats::MCCASSchema> Schema,
    std::optional<MCTargetOptions::ResultCallBackTy> ResultCallBack,
    raw_pwrite_stream *CasIDOS)
    : MCCASObjectWriter(TT, CAS, Mode, OS, std::move(Schema), ResultCallBack,
                        CasIDOS),
      MachObjectWriter(std::move(MOTW), getInternalOS(), IsLittleEndian) {
  assert(TT.isLittleEndian() == IsLittleEndian && "Endianess should match");
}

uint64_t MachOCASWriter::writeObject() {
  return emitCASObject(*this->Asm, getContext());
}

void MachOCASWriter::casForEachRelocation(
    const MCSection &Sec,
    function_ref<void(const MCFragment *, const MCCASRelocation &)> Callback) {
  auto I = getRelocations().find(&Sec);
  if (I == getRelocations().end())
    return;
  for (const RelAndSymbol &R : I->second)
    Callback(R.F, MCCASRelocation{{R.MRE.r_word0, R.MRE.r_word1, 0}});
}

std::unique_ptr<MCObjectWriter> llvm::createMachOCASWriter(
    std::unique_ptr<MCMachObjectTargetWriter> MOTW, const Triple &TT,
    cas::ObjectStore &CAS, CASBackendMode Mode, raw_pwrite_stream &OS,
    bool IsLittleEndian, std::unique_ptr<mccasformats::MCCASSchema> Schema,
    std::optional<MCTargetOptions::ResultCallBackTy> ResultCallBack,
    raw_pwrite_stream *CasIDOS) {
  return std::make_unique<MachOCASWriter>(std::move(MOTW), TT, CAS, Mode, OS,
                                          IsLittleEndian, std::move(Schema),
                                          ResultCallBack, CasIDOS);
}
