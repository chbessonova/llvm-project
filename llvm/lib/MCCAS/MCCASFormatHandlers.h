//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// This file declares the format handler factories and the helpers the handlers
/// share.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_LIB_MCCAS_MCCASFORMATHANDLERS_H
#define LLVM_LIB_MCCAS_MCCASFORMATHANDLERS_H

#include "llvm/MCCAS/MCCASObjectV1.h"
#include "llvm/TargetParser/Triple.h"
#include <memory>

namespace llvm {
namespace mccasformats {
namespace v1 {

std::unique_ptr<MCCASFormatHandler>
createMachOFormatHandler(bool IsLittleEndian);

std::unique_ptr<MCCASFormatHandler>
createCOFFFormatHandler(Triple::ArchType Arch);

template <typename T>
Expected<T> findSectionFromAsm(const MCAssemblerRef &Asm) {
  for (unsigned I = 1; I < Asm.getNumReferences(); ++I) {
    auto Node = MCObjectProxy::get(
        Asm.getSchema(), Asm.getSchema().CAS.getProxy(Asm.getReference(I)));
    if (!Node)
      return Node.takeError();
    if (auto Ref = T::Cast(*Node))
      return *Ref;
  }

  return createStringError(inconvertibleErrorCode(),
                           "cannot locate the requested section");
}

template <typename T>
Expected<uint64_t> materializeData(raw_ostream &OS, const MCAssemblerRef &Asm) {
  auto Node = findSectionFromAsm<T>(Asm);
  if (!Node)
    return Node.takeError();

  return Node->materialize(OS);
}

} // namespace v1
} // namespace mccasformats
} // namespace llvm

#endif // LLVM_LIB_MCCAS_MCCASFORMATHANDLERS_H
