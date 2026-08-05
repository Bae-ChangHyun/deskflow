/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2012 Synergy App Ltd
 * SPDX-FileCopyrightText: (C) 2008 Volker Lanz <vl@fidra.de>
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ScreenSettingsDialog.h"
#include "ui_ScreenSettingsDialog.h"

#include "deskflow/KeyMap.h"
#include "deskflow/KeyTypes.h"
#include "gui/config/Screen.h"
#include "validators/AliasValidator.h"
#include "validators/ScreenNameValidator.h"
#include "validators/ValidationError.h"
#include "widgets/KeyCaptureButton.h"

#include <QMessageBox>

using enum ScreenConfig::Modifier;
using enum ScreenConfig::SwitchCorner;
using enum ScreenConfig::Fix;

ScreenSettingsDialog::~ScreenSettingsDialog() = default;

ScreenSettingsDialog::ScreenSettingsDialog(QWidget *parent, Screen *screen, const ScreenList *screens)
    : QDialog(parent, Qt::WindowTitleHint | Qt::WindowSystemMenuHint),
      ui{std::make_unique<Ui::ScreenSettingsDialog>()},
      m_screen(screen)
{

  ui->setupUi(this);
  ui->buttonBox->button(QDialogButtonBox::Cancel)->setFocus();

  ui->lineNameEdit->setText(m_screen->name());

  const auto valNameError = new validators::ValidationError(this, ui->lblNameError);
  const auto valName = new validators::ScreenNameValidator(ui->lineNameEdit, valNameError, screens);
  ui->lineNameEdit->setValidator(valName);

  const auto valAliasError = new validators::ValidationError(this, ui->lblAliasError);
  const auto valAlias = new validators::AliasValidator(ui->lineAddAlias, valAliasError);
  ui->lineAddAlias->setValidator(valAlias);

  for (int i = 0; i < m_screen->aliases().count(); i++)
    new QListWidgetItem(m_screen->aliases()[i], ui->listAliases);

  ui->comboShift->setCurrentIndex(m_screen->modifier(static_cast<int>(Shift)));
  ui->comboCtrl->setCurrentIndex(m_screen->modifier(static_cast<int>(Ctrl)));
  ui->comboAlt->setCurrentIndex(m_screen->modifier(static_cast<int>(Alt)));
  ui->comboMeta->setCurrentIndex(m_screen->modifier(static_cast<int>(Meta)));
  ui->comboSuper->setCurrentIndex(m_screen->modifier(static_cast<int>(Super)));
  ui->comboAltGr->setCurrentIndex(m_screen->modifier(static_cast<int>(AltGr)));

  ui->chkDeadTopLeft->setChecked(m_screen->switchCorner(static_cast<int>(TopLeft)));
  ui->chkDeadTopRight->setChecked(m_screen->switchCorner(static_cast<int>(TopRight)));
  ui->chkDeadBottomLeft->setChecked(m_screen->switchCorner(static_cast<int>(BottomLeft)));
  ui->chkDeadBottomRight->setChecked(m_screen->switchCorner(static_cast<int>(BottomRight)));
  ui->sbSwitchCornerSize->setValue(m_screen->switchCornerSize());
  ui->sbMouseSpeed->setValue(m_screen->mouseSpeed());

  fillKeyNames();
  for (const auto &mapping : m_screen->keyMappings()) {
    new QListWidgetItem(mapping, ui->listKeyMappings);
  }

  ui->chkFixCapsLock->setChecked(m_screen->fix(CapsLock));
  ui->chkFixNumLock->setChecked(m_screen->fix(NumLock));
  ui->chkFixScrollLock->setChecked(m_screen->fix(ScrollLock));
  ui->chkFixXTest->setChecked(m_screen->fix(XTest));

  connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &ScreenSettingsDialog::accept);
  connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &ScreenSettingsDialog::reject);
  connect(ui->btnAddMapping, &QPushButton::clicked, this, &ScreenSettingsDialog::addKeyMapping);
  connect(ui->btnCaptureTo, &KeyCaptureButton::keyCaptured, this, [this] { ui->comboMapTo->setCurrentIndex(0); });
  connect(ui->comboMapTo, &QComboBox::currentIndexChanged, this, [this](int index) {
    if (index > 0) {
      ui->btnCaptureTo->clear();
    }
  });
  connect(ui->btnRemoveMapping, &QPushButton::clicked, this, &ScreenSettingsDialog::removeKeyMapping);
  connect(ui->listKeyMappings, &QListWidget::itemSelectionChanged, this, &ScreenSettingsDialog::keyMappingSelected);
  connect(ui->btnAddAlias, &QPushButton::clicked, this, &ScreenSettingsDialog::addAlias);
  connect(ui->btnRemoveAlias, &QPushButton::clicked, this, &ScreenSettingsDialog::removeAlias);
  connect(ui->lineAddAlias, &QLineEdit::textChanged, this, &ScreenSettingsDialog::checkNewAliasName);
  connect(ui->listAliases, &QListWidget::itemSelectionChanged, this, &ScreenSettingsDialog::aliasSelected);
}

void ScreenSettingsDialog::accept()
{
  if (ui->lineNameEdit->text().isEmpty()) {
    QMessageBox::warning(
        this, tr("Screen name is empty"),
        tr("The screen name cannot be empty. "
           "Please either fill in a name or cancel the dialog.")
    );
    return;
  }
  if (!ui->lblNameError->text().isEmpty()) {
    return;
  }

  m_screen->setName(ui->lineNameEdit->text());

  m_screen->aliases().clear();

  for (int i = 0; i < ui->listAliases->count(); i++) {
    QString alias(ui->listAliases->item(i)->text());
    if (alias == ui->lineNameEdit->text()) {
      QMessageBox::warning(
          this, tr("Screen name matches alias"),
          tr("The screen name cannot be the same as an alias. "
             "Please either remove the alias or change the screen name.")
      );
      return;
    }
    if (!m_screen->aliases().contains(alias))
      m_screen->addAlias(alias);
  }

  m_screen->setModifier(Shift, ui->comboShift->currentIndex());
  m_screen->setModifier(Ctrl, ui->comboCtrl->currentIndex());
  m_screen->setModifier(Alt, ui->comboAlt->currentIndex());
  m_screen->setModifier(Meta, ui->comboMeta->currentIndex());
  m_screen->setModifier(Super, ui->comboSuper->currentIndex());
  m_screen->setModifier(AltGr, ui->comboAltGr->currentIndex());

  m_screen->setSwitchCorner(TopLeft, ui->chkDeadTopLeft->isChecked());
  m_screen->setSwitchCorner(TopRight, ui->chkDeadTopRight->isChecked());
  m_screen->setSwitchCorner(BottomLeft, ui->chkDeadBottomLeft->isChecked());
  m_screen->setSwitchCorner(BottomRight, ui->chkDeadBottomRight->isChecked());
  m_screen->setSwitchCornerSize(ui->sbSwitchCornerSize->value());
  m_screen->setMouseSpeed(ui->sbMouseSpeed->value());

  m_screen->keyMappings().clear();
  for (int i = 0; i < ui->listKeyMappings->count(); i++) {
    m_screen->keyMappings().append(ui->listKeyMappings->item(i)->text());
  }

  m_screen->setFix(CapsLock, ui->chkFixCapsLock->isChecked());
  m_screen->setFix(NumLock, ui->chkFixNumLock->isChecked());
  m_screen->setFix(ScrollLock, ui->chkFixScrollLock->isChecked());
  m_screen->setFix(XTest, ui->chkFixXTest->isChecked());

  QDialog::accept();
}

void ScreenSettingsDialog::fillKeyNames() const
{
  ui->comboMapTo->addItem(QString(), QString());
  ui->comboMapTo->addItem(tr("Switch input source"), QStringLiteral("SwitchInputSource"));

  QStringList names;
  for (const KeyNameMapEntry *entry = kKeyNameMap; entry->m_name != nullptr; ++entry) {
    if (entry->m_id != kKeySwitchInputSource) {
      names.append(QString::fromUtf8(entry->m_name));
    }
  }
  names.sort(Qt::CaseInsensitive);

  for (const auto &name : names) {
    ui->comboMapTo->addItem(name, name);
  }

  ui->comboMapTo->setCurrentIndex(0);
  ui->btnCaptureTo->setToolTip(tr("Key this screen receives instead."));
}

void ScreenSettingsDialog::addKeyMapping()
{
  const auto captured = ui->btnCaptureKey->capturedKey();
  if (captured == kKeyNone) {
    ui->lblMappingError->setText(tr("Press the key you want to map first"));
    return;
  }

  const auto from = QString::fromStdString(deskflow::KeyMap::formatKey(captured, 0));

  QString to;
  if (const auto capturedTo = ui->btnCaptureTo->capturedKey(); capturedTo != kKeyNone) {
    to = QString::fromStdString(deskflow::KeyMap::formatKey(capturedTo, 0));
  } else if (const auto data = ui->comboMapTo->currentData().toString(); !data.isEmpty()) {
    to = data;
  } else {
    to = ui->comboMapTo->currentText().trimmed();
  }

  if (to.isEmpty()) {
    ui->lblMappingError->setText(tr("Choose what the key should send"));
    return;
  }

  KeyID parsed = kKeyNone;
  if (!deskflow::KeyMap::parseKey(to.toStdString(), parsed) || parsed == kKeyNone) {
    ui->lblMappingError->setText(tr("Unknown key: %1").arg(to));
    return;
  }

  if (!ui->listKeyMappings->findItems(from + QStringLiteral(","), Qt::MatchStartsWith).isEmpty()) {
    ui->lblMappingError->setText(tr("%1 is already mapped").arg(from));
    return;
  }

  ui->lblMappingError->clear();
  new QListWidgetItem(QStringLiteral("%1,%2").arg(from, to), ui->listKeyMappings);
  ui->btnCaptureKey->clear();
  ui->btnCaptureTo->clear();
  ui->comboMapTo->setCurrentIndex(0);
}

void ScreenSettingsDialog::removeKeyMapping() const
{
  qDeleteAll(ui->listKeyMappings->selectedItems());
}

void ScreenSettingsDialog::keyMappingSelected() const
{
  ui->btnRemoveMapping->setEnabled(!ui->listKeyMappings->selectedItems().isEmpty());
}

void ScreenSettingsDialog::addAlias()
{
  if (!ui->lineAddAlias->text().isEmpty() &&
      ui->listAliases->findItems(ui->lineAddAlias->text(), Qt::MatchFixedString).isEmpty()) {
    new QListWidgetItem(ui->lineAddAlias->text(), ui->listAliases);
    ui->lineAddAlias->clear();
  }
}

void ScreenSettingsDialog::removeAlias() const
{
  QList<QListWidgetItem *> items = ui->listAliases->selectedItems();
  qDeleteAll(items);
}

void ScreenSettingsDialog::checkNewAliasName(const QString &text)
{
  ui->btnAddAlias->setEnabled(!text.isEmpty() && ui->lblAliasError->text().isEmpty());
}

void ScreenSettingsDialog::aliasSelected()
{
  ui->btnRemoveAlias->setEnabled(!ui->listAliases->selectedItems().isEmpty());
}
