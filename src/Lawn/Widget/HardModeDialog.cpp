#include "HardModeDialog.h"
#include "../HardModeMod.h"
#include "../../LawnApp.h"
#include "../../Resources.h"
#include "../LawnCommon.h"
#include "widget/Checkbox.h"
#include "widget/EditWidget.h"
#include "widget/WidgetManager.h"

#include <cctype>
#include <string>

HardModeDialog::HardModeDialog(LawnApp* theApp) :
	LawnDialog(
		theApp,
		Dialogs::DIALOG_MESSAGE,
		true,
		"Hard Mode",
		"No lawnmowers removes them from every level.\nSpawn multiplier stacks extra copies of each zombie that appears (1 = normal).",
		"OK",
		Dialog::BUTTONS_OK_CANCEL)
{
	mVerticalCenterText = false;

	HardMode_Load();
	mNoMowersCheckbox = MakeNewCheckbox(HardModeDialog_NoMowers, this, HardMode_NoMowers());
	mMultEdit = CreateEditWidget(HardModeDialog_MultEdit, this, this);
	mMultEdit->mMaxChars = 2;
	mMultEdit->SetFont(Sexy::FONT_DWARVENTODCRAFT18);
	mMultEdit->SetText(std::to_string(HardMode_SpawnMultiplier()));

	CalcSize(0, 70);
}

HardModeDialog::~HardModeDialog() = default;

void HardModeDialog::AddedToManager(Sexy::WidgetManager* theWidgetManager)
{
	LawnDialog::AddedToManager(theWidgetManager);
	AddWidget(mNoMowersCheckbox.get());
	AddWidget(mMultEdit.get());
	theWidgetManager->SetFocus(mMultEdit.get());
}

void HardModeDialog::RemovedFromManager(Sexy::WidgetManager* theWidgetManager)
{
	LawnDialog::RemovedFromManager(theWidgetManager);
	RemoveWidget(mNoMowersCheckbox.get());
	RemoveWidget(mMultEdit.get());
}

void HardModeDialog::Resize(int theX, int theY, int theWidth, int theHeight)
{
	LawnDialog::Resize(theX, theY, theWidth, theHeight);
	mNoMowersCheckbox->Resize(mContentInsets.mLeft + 24, 150, 46, 45);
	mMultEdit->Resize(mContentInsets.mLeft + 24, 210, 80, 28);
}

void HardModeDialog::Draw(Sexy::Graphics* g)
{
	LawnDialog::Draw(g);
	g->SetFont(Sexy::FONT_DWARVENTODCRAFT18);
	g->SetColor(Sexy::Color::White);
	WriteWordWrapped(g, Sexy::Rect(mContentInsets.mLeft + 80, 158, mWidth - 120, 40), "No lawnmowers", 0, 0);
	WriteWordWrapped(g, Sexy::Rect(mContentInsets.mLeft + 110, 214, mWidth - 140, 40), "Spawn multiplier (1-10)", 0, 0);
	if (mMultEdit)
		DrawEditBox(g, mMultEdit.get());
}

void HardModeDialog::CheckboxChecked(int theId, bool checked)
{
	if (theId == HardModeDialog_NoMowers)
		HardMode_SetNoMowers(checked);
}

void HardModeDialog::EditWidgetText(int, const std::string&)
{
	// Enter = OK
	ButtonDepress(mId + 2000);
}

void HardModeDialog::ButtonDepress(int theId)
{
	if (theId == mId + 2000 || theId == 1000)
	{
		HardMode_SetNoMowers(mNoMowersCheckbox && mNoMowersCheckbox->IsChecked());
		int mult = 1;
		if (mMultEdit)
		{
			std::string s = mMultEdit->mString;
			int v = 0;
			for (char c : s)
			{
				if (c >= '0' && c <= '9')
					v = v * 10 + (c - '0');
			}
			if (v >= 1)
				mult = v;
		}
		HardMode_SetSpawnMultiplier(mult);
		HardMode_Save();
		mApp->KillDialog(mId);
	}
	else if (theId == mId + 2001 || theId == 1001)
	{
		mApp->KillDialog(mId);
	}
}

void ShowHardModeDialog(LawnApp* theApp)
{
	HardMode_Load();
	HardModeDialog* dlg = new HardModeDialog(theApp);
	theApp->AddDialog(dlg->mId, dlg);
}
