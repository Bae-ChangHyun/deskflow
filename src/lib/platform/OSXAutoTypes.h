/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2022 Synergy App Ltd
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */
#pragma once

#include <Carbon/Carbon.h>
#include <dispatch/dispatch.h>
#include <functional>
#include <memory>
#include <mutex>
#include <pthread.h>

using CFDeallocator = decltype(&CFRelease);
using AutoCFArray = std::unique_ptr<const __CFArray, CFDeallocator>;
using AutoCFDictionary = std::unique_ptr<const __CFDictionary, CFDeallocator>;
using AutoTISInputSourceRef = std::unique_ptr<__TISInputSource, CFDeallocator>;

inline std::mutex g_tisMutex;

// macOS 27 traps when TIS/TSM runs off the main queue, so hop there first.
// Take g_tisMutex inside func, never around this call, or the main thread deadlocks waiting for it.
template <typename Func> inline void runOnMainTISQueue(Func &&func)
{
  if (pthread_main_np()) {
    func();
    return;
  }

  std::function<void()> boxed(std::forward<Func>(func));
  dispatch_sync_f(dispatch_get_main_queue(), &boxed, [](void *context) {
    (*static_cast<std::function<void()> *>(context))();
  });
}
