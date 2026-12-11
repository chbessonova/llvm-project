//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
///
/// \file
/// The interface between MCCAS (llvm/MCCAS) and the CAS object writers.
///
//===----------------------------------------------------------------------===//

#ifndef LLVM_MC_MCCASOBJECTWRITER_H
#define LLVM_MC_MCCASOBJECTWRITER_H

#include "llvm/ADT/STLFunctionalExtras.h"
#include "llvm/ADT/SmallString.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/ADT/bit.h"
#include "llvm/MC/MCCASFormatSchemaBase.h"
#include "llvm/MC/MCTargetOptions.h"
#include "llvm/Support/Compiler.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/TargetParser/Triple.h"
#include <cstdint>
#include <memory>
#include <optional>

namespace llvm {

class MCAssembler;
class MCContext;
class MCFragment;
class MCSection;

namespace mccasformats {
inline uint8_t getAddressSize(const Triple &Target) {
  return Target.isArch32Bit() ? 4 : 8;
}

inline endianness getEndian(const Triple &Target) {
  return Target.isLittleEndian() ? endianness::little : endianness::big;
}
} // namespace mccasformats

/// A relocation as raw words. The object format defines what they mean; words
/// it doesn't use are zero.
struct MCCASRelocation {
  uint32_t Words[3] = {0, 0, 0};
};

/// The object writer interface that MCCAS drives. The writer renders the object
/// file stage by stage into an internal buffer, and MCCAS stores the bytes of
/// each stage in the CAS.
class LLVM_ABI MCCASObjectWriter {
public:
  const Triple Target;
  cas::ObjectStore &CAS;
  CASBackendMode Mode;
  std::optional<MCTargetOptions::ResultCallBackTy> ResultCallBack;

  MCCASObjectWriter(const Triple &TT, cas::ObjectStore &CAS,
                    CASBackendMode Mode, raw_pwrite_stream &OS,
                    std::unique_ptr<mccasformats::MCCASSchema> Schema,
                    std::optional<MCTargetOptions::ResultCallBackTy> CallBack,
                    raw_pwrite_stream *CasIDOS);
  virtual ~MCCASObjectWriter();

  uint8_t getAddressSize() const {
    return mccasformats::getAddressSize(Target);
  }
  endianness getEndian() const { return mccasformats::getEndian(Target); }

  /// Start a stage: getContent() returns what is written from here on.
  void resetBuffer() { OSOffset = InternalOS.tell(); }
  StringRef getContent() const { return InternalBuffer.substr(OSOffset); }

  /// \name Stages, in the order MCCAS runs them.
  /// @{

  /// Finalize the layout and the symbol table. Writes nothing.
  virtual void casPrepare(MCAssembler &Asm) = 0;
  /// The file header and the rest of the layout description.
  virtual void casWriteHeader(MCAssembler &Asm) = 0;
  /// The data of all sections. Called only in Verify mode.
  virtual void casWriteSectionData(MCAssembler &Asm) = 0;
  /// The relocations, if the format keeps them in one region after the
  /// section data; otherwise nothing.
  virtual void casWriteRelocations(MCAssembler &Asm) = 0;
  /// What follows the relocations, up to the string table.
  virtual void casWriteLinkEdit(MCAssembler &Asm) = 0;
  virtual void casWriteStringTable(MCAssembler &Asm) = 0;

  /// @}

  /// The number of zero bytes that follow the data of \p Sec in the file.
  virtual uint64_t casGetPaddingSize(const MCAssembler &Asm,
                                     const MCSection *Sec) const = 0;

  /// Call \p Callback for each relocation of \p Sec, in the format's order,
  /// with the fragment of its fixup (null if unknown).
  virtual void casForEachRelocation(
      const MCSection &Sec,
      function_ref<void(const MCFragment *, const MCCASRelocation &)>
          Callback) = 0;

protected:
  /// Build the CAS object and write the output of the backend mode, for the
  /// format's writeObject(). Returns the bytes written; errors go to \p Ctx.
  uint64_t emitCASObject(MCAssembler &Asm, MCContext &Ctx);

  /// The stream the format's MCObjectWriter writes to.
  raw_pwrite_stream &getInternalOS() { return InternalOS; }
  /// All stages written so far; in Verify mode, the whole object file.
  StringRef getInternalBuffer() const { return InternalBuffer; }
  /// Empty the internal stream, so that the next object starts at offset 0.
  void resetInternalBuffer() {
    InternalBuffer.clear();
    OSOffset = 0;
  }

private:
  raw_pwrite_stream &OS;
  raw_pwrite_stream *CasIDOS;

  SmallString<512> InternalBuffer;
  raw_svector_ostream InternalOS;
  uint64_t OSOffset = 0;

  std::unique_ptr<mccasformats::MCCASSchema> Schema;
};

} // namespace llvm

#endif // LLVM_MC_MCCASOBJECTWRITER_H
