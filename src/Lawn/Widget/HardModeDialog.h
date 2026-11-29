#ifndef __HARDMODEDIALOG_H__
#define __HARDMODEDIALOG_H__

#include "LawnDialog.h"
#include "widget/EditListener.h"
#include "widget/CheckboxListener.h"
#include <memory>

class LawnApp;
class LawnEditWidget;
namespace Sexy
{
class Checkbox;
}

class HardModeDialog : public LawnDialog, public Sexy::EditListener, public Sexy::CheckboxListener
{
protected:
	enum
	{
		HardModeDialog_NoMowers = 1,
		HardModeDialog_MultEdit = 2,
	};

public:
	std::unique_ptr<Sexy::Checkbox> mNoMowersCheckbox;
	std::unique_ptr<LawnEditWidget> mMultEdit;

public:
	HardModeDialog(LawnApp* theApp);
	~HardModeDialog() override;

	void AddedToManager(Sexy::WidgetManager* theWidgetManager) override;
	void RemovedFromManager(Sexy::WidgetManager* theWidgetManager) override;
	void Resize(int theX, int theY, int theWidth, int theHeight) override;
	void Draw(Sexy::Graphics* g) override;
	void ButtonDepress(int theId) override;
	void CheckboxChecked(int theId, bool checked) override;
	void EditWidgetText(int theId, const std::string& theString) override;
};

void ShowHardModeDialog(LawnApp* theApp);

#endif
