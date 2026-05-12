/*
 * Copyright (C) 2025  Tetex7
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

//
// Created by tete on 12/09/2025.
//

#ifndef TGVM_MACROS_H
#define TGVM_MACROS_H

#include <libtgvm/tgvm_config.h>

#if !defined(TGVM_PUB_API_OPEN)
#   ifndef TGVM_CONFIG_STATIC_ONLY
#       ifdef TGVM_ON_UNIX
#           define TGVM_PUB_API_OPEN __attribute__((visibility("default")))
#       elif defined(TGVM_ON_WIN32)
#           ifdef BUILDING_TGVM
#               define TGVM_PUB_API_OPEN __declspec(dllexport)
#           else
#               define TGVM_PUB_API_OPEN __declspec(dllimport)
#           endif
#       endif
#   else
#       define TGVM_PUB_API_OPEN
#   endif
#endif

#ifndef TGVM_DEPRECATED
#   if defined(TGVM_ON_MSVC) || defined(TGVM_ON_WIN32)
#       define TGVM_DEPRECATED __declspec(deprecated)
#   else
#       define TGVM_DEPRECATED __attribute__ ((deprecated))
#   endif
#endif

#ifndef TGVM_MSG_DEPRECATED
#   if defined(TGVM_ON_MSVC) || defined(TGVM_ON_WIN32)
#       define TGVM_MSG_DEPRECATED(msg) __declspec(deprecated(msg))
#   else
#       define TGVM_MSG_DEPRECATED(msg) __attribute__ ((deprecated(msg)))
#   endif
#endif

#ifndef TGVM_FORCE_INLINE
#   if defined(TGVM_ON_MSVC) || defined(TGVM_ON_WIN32)
#       define TGVM_FORCE_INLINE __forceinline
#   else
#       define TGVM_FORCE_INLINE __attribute__((always_inline)) static inline
#   endif
#endif

#ifndef TGVM_NO_RETURN
#   if defined(TGVM_ON_MSVC) || defined(TGVM_ON_WIN32)
#       define TGVM_NO_RETURN __declspec(noreturn)
#   else
#       define TGVM_NO_RETURN __attribute__ ((__noreturn__))
#   endif
#endif

#ifndef TGVM_WEAK
#   if defined(TGVM_ON_MSVC)
#       define TGVM_WEAK
#   elif  defined(TGVM_ON_WIN32) && (defined(TGVM_ON_GCC) || defined(TGVM_ON_CLANG)) && defined(TGVM_CONFIG_STATIC_ONLY)
#       define TGVM_WEAK __declspec(weak)
#   else
#       define TGVM_WEAK __attribute__ ((weak))
#   endif
#endif

#ifndef TGVM_NO_IMPLICIT_PADDING
#   define TGVM_NO_IMPLICIT_PADDING __attribute__((packed))
#endif

#ifdef __cplusplus
#define TGVM_CPP_COMPAT_START extern "C" {
#define TGVM_CPP_COMPAT_END }
#else
#define TGVM_CPP_COMPAT_START
#define TGVM_CPP_COMPAT_END
#endif

#ifdef __cplusplus
#   ifndef TGVM_C_CALL
#       define TGVM_C_CALL extern "C"
#   endif
#endif

#ifndef TGVM_READONLY
#   define TGVM_READONLY const
#endif

#endif //TGVM_MACROS_H
