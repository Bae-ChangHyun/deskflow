/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include <ApplicationServices/ApplicationServices.h>

#include <cstdint>

namespace deskflow::platform {

inline constexpr int64_t kSyntheticMouseEventTag = 0x4465736b666c6f77;

inline bool shouldShowCursorOnSecondaryEvent(CGEventType type, CGEventRef event, int32_t xCenter, int32_t yCenter)
{
  if (type != kCGEventMouseMoved ||
      CGEventGetIntegerValueField(event, kCGEventSourceUserData) == kSyntheticMouseEventTag) {
    return false;
  }

  const auto pos = CGEventGetLocation(event);
  return pos.x != xCenter || pos.y != yCenter;
}

} // namespace deskflow::platform
