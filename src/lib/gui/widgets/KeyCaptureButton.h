/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "deskflow/KeyTypes.h"

#include <QPushButton>

/**
 * @brief Button that records the next key press and reports it as a KeyID
 *
 * The key is read from the native virtual key, so it names the key the server
 * will actually send rather than whatever the local Qt layout makes of it.
 */
class KeyCaptureButton : public QPushButton
{
  Q_OBJECT

public:
  explicit KeyCaptureButton(QWidget *parent = nullptr);

  /**
   * @brief capturedKey
   * @return the recorded key, kKeyNone when nothing was recorded
   */
  [[nodiscard]] KeyID capturedKey() const
  {
    return m_capturedKey;
  }

  /**
   * @brief clear forget the recorded key
   */
  void clear();

Q_SIGNALS:
  void keyCaptured(KeyID key);

protected:
  void keyPressEvent(QKeyEvent *event) override;
  void focusOutEvent(QFocusEvent *event) override;

private:
  void startCapture();
  void stopCapture();
  void updateText();

  KeyID m_capturedKey = kKeyNone;
  bool m_capturing = false;
};
