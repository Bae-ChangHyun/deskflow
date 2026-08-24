/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "OSXScreenTests.h"

#include "platform/OSXScreenCursor.h"

namespace {
CGEventRef mouseMoveAt(CGPoint point)
{
  return CGEventCreateMouseEvent(nullptr, kCGEventMouseMoved, point, kCGMouseButtonLeft);
}
} // namespace

void OSXScreenTests::secondaryMouseMoveShowsCursor()
{
  const auto event = mouseMoveAt(CGPointMake(100, 100));
  QVERIFY(event != nullptr);
  QVERIFY(deskflow::platform::shouldShowCursorOnSecondaryEvent(kCGEventMouseMoved, event, 50, 50));
  CFRelease(event);
}

void OSXScreenTests::secondarySyntheticMouseMoveKeepsCursorHidden()
{
  const auto event = mouseMoveAt(CGPointMake(100, 100));
  QVERIFY(event != nullptr);
  CGEventSetIntegerValueField(event, kCGEventSourceUserData, deskflow::platform::kSyntheticMouseEventTag);
  QVERIFY(!deskflow::platform::shouldShowCursorOnSecondaryEvent(kCGEventMouseMoved, event, 50, 50));
  CFRelease(event);
}

void OSXScreenTests::secondaryMouseMoveAtCenterKeepsCursorHidden()
{
  const auto event = mouseMoveAt(CGPointMake(50, 50));
  QVERIFY(event != nullptr);
  QVERIFY(!deskflow::platform::shouldShowCursorOnSecondaryEvent(kCGEventMouseMoved, event, 50, 50));
  CFRelease(event);
}

QTEST_MAIN(OSXScreenTests)
