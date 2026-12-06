//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file implements the out-of-line parts of MCCASObjectWriter.
///
//===----------------------------------------------------------------------===//

#include "llvm/MC/MCCASObjectWriter.h"
#include "llvm/CAS/ObjectStore.h"
#include "llvm/CASUtil/Utils.h"
#include "llvm/MC/MCContext.h"
#include "llvm/Support/Error.h"

using namespace llvm;
using namespace llvm::cas;

MCCASObjectWriter::MCCASObjectWriter(
    const Triple &TT, cas::ObjectStore &CAS, CASBackendMode Mode,
    raw_pwrite_stream &OS, std::unique_ptr<mccasformats::MCCASSchema> Schema,
    std::optional<MCTargetOptions::ResultCallBackTy> ResultCallBack,
    raw_pwrite_stream *CasIDOS)
    : Target(TT), CAS(CAS), Mode(Mode), ResultCallBack(ResultCallBack), OS(OS),
      CasIDOS(CasIDOS), InternalOS(InternalBuffer), Schema(std::move(Schema)) {}

// Out of line, to pin the vtable to this file.
MCCASObjectWriter::~MCCASObjectWriter() = default;

uint64_t MCCASObjectWriter::emitCASObject(MCAssembler &Asm, MCContext &Ctx) {
  uint64_t StartOffset = OS.tell();
  auto CASObj = Schema->createFromMCAssembler(*this, Asm, nullptr);
  if (!CASObj) {
    Ctx.reportError(SMLoc(), toString(CASObj.takeError()));
    return 0;
  }

  auto VerifyObject = [&]() -> Error {
    SmallString<512> ObjectBuffer;
    raw_svector_ostream ObjectOS(ObjectBuffer);
    if (auto E = Schema->serializeObjectFile(*CASObj, ObjectOS))
      return E;

    if (ObjectBuffer.str() != getInternalBuffer())
      return createStringError(
          inconvertibleErrorCode(),
          "CASBackend output round-trip verification error");

    OS << ObjectBuffer;
    return Error::success();
  };

  if (CasIDOS)
    writeCASIDBuffer(CASObj->getID(), *CasIDOS);

  // If there is a callback, then just hand off the result through callback.
  if (ResultCallBack) {
    if (auto E = (*ResultCallBack)(CASObj->getID()))
      Ctx.reportError(SMLoc(), toString(std::move(E)));
  }

  switch (Mode) {
  case CASBackendMode::CASID:
    writeCASIDBuffer(CASObj->getID(), OS);
    break;
  case CASBackendMode::Native: {
    // Like Verify below: the output is unusable after an error, and
    // materializing it can take a lot of memory (sections are buffered).
    if (Ctx.hadError())
      break;
    auto E = Schema->serializeObjectFile(*CASObj, OS);
    if (E)
      Ctx.reportError(SMLoc(), toString(std::move(E)));
    break;
  }
  case CASBackendMode::Verify: {
    if (!Ctx.hadError()) {
      // Verify only when there is no error.
      if (auto E = VerifyObject())
        Ctx.reportError(SMLoc(), toString(std::move(E)));
    }
  }
  }

  return OS.tell() - StartOffset;
}
