/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "KeyCaptureButton.h"

#include "deskflow/KeyMap.h"

#if defined(Q_OS_LINUX)
#include "platform/XDGKeyUtil.h"
#endif

#include <QKeyEvent>

KeyCaptureButton::KeyCaptureButton(QWidget *parent) : QPushButton(parent)
{
  setCheckable(true);
  updateText();
  connect(this, &QPushButton::clicked, this, [this] {
    if (isChecked()) {
      startCapture();
    } else {
      stopCapture();
    }
  });
}

void KeyCaptureButton::clear()
{
  m_capturedKey = kKeyNone;
  updateText();
}

void KeyCaptureButton::startCapture()
{
  m_capturing = true;
  grabKeyboard();
  setText(tr("Press a key..."));
}

void KeyCaptureButton::stopCapture()
{
  m_capturing = false;
  releaseKeyboard();
  setChecked(false);
  updateText();
}

void KeyCaptureButton::keyPressEvent(QKeyEvent *event)
{
  if (!m_capturing) {
    QPushButton::keyPressEvent(event);
    return;
  }

  event->accept();

  if (event->key() == Qt::Key_Escape) {
    stopCapture();
    return;
  }

  KeyID key = kKeyNone;
#if defined(Q_OS_LINUX)
  key = XDGKeyUtil::mapKeySymToKeyID(event->nativeVirtualKey());
#endif

  if (key == kKeyNone) {
    setText(tr("Unrecognized key"));
    return;
  }

  m_capturedKey = key;
  stopCapture();
  Q_EMIT keyCaptured(key);
}

void KeyCaptureButton::focusOutEvent(QFocusEvent *event)
{
  if (m_capturing) {
    stopCapture();
  }

  QPushButton::focusOutEvent(event);
}

void KeyCaptureButton::updateText()
{
  if (m_capturedKey == kKeyNone) {
    setText(tr("Click, then press a key"));
    return;
  }

  setText(QString::fromStdString(deskflow::KeyMap::formatKey(m_capturedKey, 0)));
}
