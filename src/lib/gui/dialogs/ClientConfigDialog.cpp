/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ClientConfigDialog.h"
#include "ui_ClientConfigDialog.h"

#include "common/Settings.h"

#include <QPushButton>

namespace {

struct InputSourceKeyOption
{
  const char *label;
  const char *keyName;
};

const InputSourceKeyOption kInputSourceKeyOptions[] = {
    {QT_TRANSLATE_NOOP("ClientConfigDialog", "Right Option"), "Alt_R"},
    {QT_TRANSLATE_NOOP("ClientConfigDialog", "Left Option"), "Alt_L"},
    {QT_TRANSLATE_NOOP("ClientConfigDialog", "Right Command"), "Super_R"},
    {QT_TRANSLATE_NOOP("ClientConfigDialog", "Right Control"), "Control_R"},
    {QT_TRANSLATE_NOOP("ClientConfigDialog", "Hangul"), "Hangul"},
    {QT_TRANSLATE_NOOP("ClientConfigDialog", "Henkan"), "Henkan"},
    {"F13", "F13"},
    {"F14", "F14"},
    {"F15", "F15"},
    {"F16", "F16"},
    {"F17", "F17"},
    {"F18", "F18"},
    {"F19", "F19"},
    {"F20", "F20"}
};

} // namespace

ClientConfigDialog::ClientConfigDialog(QWidget *parent) : QDialog(parent), ui(new Ui::ClientConfigDialog)
{
  ui->setupUi(this);
  fillInputSourceKeys();
#if !defined(Q_OS_MACOS)
  ui->groupMacReliability->setVisible(false);
  ui->groupInputSource->setVisible(false);
#endif
  updateText();
  initConnections();
  load();
  setButtonBoxEnabledButtons();
}

ClientConfigDialog::~ClientConfigDialog()
{
  delete ui;
}

void ClientConfigDialog::changeEvent(QEvent *e)
{
  QDialog::changeEvent(e);
  if (e->type() == QEvent::LanguageChange) {
    ui->retranslateUi(this);
    updateText();
  }
}

void ClientConfigDialog::updateText() const
{
  ui->buttonBox->button(QDialogButtonBox::Save)->setToolTip(tr("Close and save changes"));
  ui->buttonBox->button(QDialogButtonBox::Cancel)->setToolTip(tr("Close and forget changes"));
  ui->buttonBox->button(QDialogButtonBox::Reset)->setToolTip(tr("Reset to stored values"));
  ui->buttonBox->button(QDialogButtonBox::RestoreDefaults)->setToolTip(tr("Reset to default values"));
}

void ClientConfigDialog::fillInputSourceKeys() const
{
  for (const auto &option : kInputSourceKeyOptions) {
    ui->comboInputSourceKey->addItem(tr(option.label), QString::fromLatin1(option.keyName));
  }
}

void ClientConfigDialog::setInputSourceKey(const QString &keyName) const
{
  const int index = ui->comboInputSourceKey->findData(keyName);
  ui->comboInputSourceKey->setCurrentIndex(index < 0 ? 0 : index);
}

QString ClientConfigDialog::inputSourceKey() const
{
  return ui->comboInputSourceKey->currentData().toString();
}

void ClientConfigDialog::initConnections() const
{
  connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &ClientConfigDialog::save);
  connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
  connect(ui->buttonBox->button(QDialogButtonBox::Reset), &QPushButton::clicked, this, &ClientConfigDialog::load);
  connect(
      ui->buttonBox->button(QDialogButtonBox::RestoreDefaults), &QPushButton::clicked, this,
      &ClientConfigDialog::resetToDefault
  );

  connect(
      ui->cbDynamicConnectTime, &QCheckBox::checkStateChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons
  );
  connect(ui->cbRestartOnWake, &QCheckBox::checkStateChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons);
  connect(ui->cbMemoryWatchdog, &QCheckBox::checkStateChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons);
  connect(ui->cbMemoryWatchdog, &QCheckBox::toggled, ui->sbMemoryWatchdogLimit, &QSpinBox::setEnabled);
  connect(ui->sbMemoryWatchdogLimit, &QSpinBox::valueChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons);
  connect(
      ui->cbInputSourceSwitch, &QCheckBox::checkStateChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons
  );
  connect(ui->cbInputSourceSwitch, &QCheckBox::toggled, ui->comboInputSourceKey, &QComboBox::setEnabled);
  connect(
      ui->comboInputSourceKey, &QComboBox::currentIndexChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons
  );
  connect(ui->cbLanguageSync, &QCheckBox::checkStateChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons);
  connect(ui->cbYScrollInvert, &QCheckBox::checkStateChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons);
  connect(ui->sbYScrollScale, &QDoubleSpinBox::valueChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons);
  connect(ui->cbXScrollInvert, &QCheckBox::checkStateChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons);
  connect(ui->sbXScrollScale, &QDoubleSpinBox::valueChanged, this, &ClientConfigDialog::setButtonBoxEnabledButtons);
}

bool ClientConfigDialog::isModified() const
{
  return (ui->cbDynamicConnectTime->isChecked() != Settings::value(Settings::Client::DynamicConnectionRetry).toBool()
         ) ||
         (ui->cbRestartOnWake->isChecked() != Settings::value(Settings::Client::RestartOnWake).toBool()) ||
         (ui->cbMemoryWatchdog->isChecked() != Settings::value(Settings::Client::MemoryWatchdog).toBool()) ||
         (ui->sbMemoryWatchdogLimit->value() != Settings::value(Settings::Client::MemoryWatchdogLimitMb).toInt()) ||
         (ui->cbInputSourceSwitch->isChecked() != Settings::value(Settings::Client::InputSourceSwitch).toBool()) ||
         (inputSourceKey() != Settings::value(Settings::Client::InputSourceSwitchKey).toString()) ||
         (ui->cbLanguageSync->isChecked() != Settings::value(Settings::Client::LanguageSync).toBool()) ||
         (ui->cbYScrollInvert->isChecked() != Settings::value(Settings::Client::InvertYScroll).toBool()) ||
         (ui->sbYScrollScale->value() != Settings::value(Settings::Client::YScrollScale).toDouble()) ||
         (ui->cbXScrollInvert->isChecked() != Settings::value(Settings::Client::InvertXScroll).toBool()) ||
         (ui->sbXScrollScale->value() != Settings::value(Settings::Client::XScrollScale).toDouble());
}

bool ClientConfigDialog::isDefault() const
{
  return (ui->cbDynamicConnectTime->isChecked() ==
          Settings::defaultValue(Settings::Client::DynamicConnectionRetry).toBool()) &&
         (ui->cbRestartOnWake->isChecked() == Settings::defaultValue(Settings::Client::RestartOnWake).toBool()) &&
         (ui->cbMemoryWatchdog->isChecked() == Settings::defaultValue(Settings::Client::MemoryWatchdog).toBool()) &&
         (ui->sbMemoryWatchdogLimit->value() == Settings::defaultValue(Settings::Client::MemoryWatchdogLimitMb).toInt()
         ) &&
         (ui->cbInputSourceSwitch->isChecked() == Settings::defaultValue(Settings::Client::InputSourceSwitch).toBool()
         ) &&
         (inputSourceKey() == Settings::defaultValue(Settings::Client::InputSourceSwitchKey).toString()) &&
         (ui->cbLanguageSync->isChecked() == Settings::defaultValue(Settings::Client::LanguageSync).toBool()) &&
         (ui->cbYScrollInvert->isChecked() == Settings::defaultValue(Settings::Client::InvertYScroll).toBool()) &&
         (ui->sbYScrollScale->value() == Settings::defaultValue(Settings::Client::YScrollScale).toDouble()) &&
         (ui->cbXScrollInvert->isChecked() == Settings::defaultValue(Settings::Client::InvertXScroll).toBool()) &&
         (ui->sbXScrollScale->value() == Settings::defaultValue(Settings::Client::XScrollScale).toDouble());
}

void ClientConfigDialog::setButtonBoxEnabledButtons() const
{
  const bool modified = isModified();
  ui->buttonBox->button(QDialogButtonBox::Save)->setEnabled(modified);
  ui->buttonBox->button(QDialogButtonBox::Reset)->setEnabled(modified);
  ui->buttonBox->button(QDialogButtonBox::RestoreDefaults)->setEnabled(!isDefault());
}

void ClientConfigDialog::load()
{
  ui->cbDynamicConnectTime->setChecked(Settings::value(Settings::Client::DynamicConnectionRetry).toBool());
  ui->cbRestartOnWake->setChecked(Settings::value(Settings::Client::RestartOnWake).toBool());
  ui->cbMemoryWatchdog->setChecked(Settings::value(Settings::Client::MemoryWatchdog).toBool());
  ui->sbMemoryWatchdogLimit->setValue(Settings::value(Settings::Client::MemoryWatchdogLimitMb).toInt());
  ui->sbMemoryWatchdogLimit->setEnabled(ui->cbMemoryWatchdog->isChecked());
  ui->cbInputSourceSwitch->setChecked(Settings::value(Settings::Client::InputSourceSwitch).toBool());
  setInputSourceKey(Settings::value(Settings::Client::InputSourceSwitchKey).toString());
  ui->comboInputSourceKey->setEnabled(ui->cbInputSourceSwitch->isChecked());
  ui->cbLanguageSync->setChecked(Settings::value(Settings::Client::LanguageSync).toBool());
  ui->cbYScrollInvert->setChecked(Settings::value(Settings::Client::InvertYScroll).toBool());
  ui->sbYScrollScale->setValue(Settings::value(Settings::Client::YScrollScale).toDouble());
  ui->cbXScrollInvert->setChecked(Settings::value(Settings::Client::InvertXScroll).toBool());
  ui->sbXScrollScale->setValue(Settings::value(Settings::Client::XScrollScale).toDouble());
}

void ClientConfigDialog::resetToDefault()
{
  ui->cbDynamicConnectTime->setChecked(Settings::defaultValue(Settings::Client::DynamicConnectionRetry).toBool());
  ui->cbRestartOnWake->setChecked(Settings::defaultValue(Settings::Client::RestartOnWake).toBool());
  ui->cbMemoryWatchdog->setChecked(Settings::defaultValue(Settings::Client::MemoryWatchdog).toBool());
  ui->sbMemoryWatchdogLimit->setValue(Settings::defaultValue(Settings::Client::MemoryWatchdogLimitMb).toInt());
  ui->cbInputSourceSwitch->setChecked(Settings::defaultValue(Settings::Client::InputSourceSwitch).toBool());
  setInputSourceKey(Settings::defaultValue(Settings::Client::InputSourceSwitchKey).toString());
  ui->cbLanguageSync->setChecked(Settings::defaultValue(Settings::Client::LanguageSync).toBool());
  ui->cbYScrollInvert->setChecked(Settings::defaultValue(Settings::Client::InvertYScroll).toBool());
  ui->sbYScrollScale->setValue(Settings::defaultValue(Settings::Client::YScrollScale).toDouble());
  ui->cbXScrollInvert->setChecked(Settings::defaultValue(Settings::Client::InvertXScroll).toBool());
  ui->sbXScrollScale->setValue(Settings::defaultValue(Settings::Client::XScrollScale).toDouble());
}

void ClientConfigDialog::save()
{
  Settings::setValue(Settings::Client::DynamicConnectionRetry, ui->cbDynamicConnectTime->isChecked());
  Settings::setValue(Settings::Client::RestartOnWake, ui->cbRestartOnWake->isChecked());
  Settings::setValue(Settings::Client::MemoryWatchdog, ui->cbMemoryWatchdog->isChecked());
  Settings::setValue(Settings::Client::MemoryWatchdogLimitMb, ui->sbMemoryWatchdogLimit->value());
  Settings::setValue(Settings::Client::InputSourceSwitch, ui->cbInputSourceSwitch->isChecked());
  Settings::setValue(Settings::Client::InputSourceSwitchKey, inputSourceKey());
  Settings::setValue(Settings::Client::LanguageSync, ui->cbLanguageSync->isChecked());
  Settings::setValue(Settings::Client::InvertYScroll, ui->cbYScrollInvert->isChecked());
  Settings::setValue(Settings::Client::YScrollScale, ui->sbYScrollScale->value());
  Settings::setValue(Settings::Client::InvertXScroll, ui->cbXScrollInvert->isChecked());
  Settings::setValue(Settings::Client::XScrollScale, ui->sbXScrollScale->value());
  QDialog::accept();
}
