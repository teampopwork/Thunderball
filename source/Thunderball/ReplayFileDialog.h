#ifndef __REPLAY_FILE_DIALOG_H__
#define __REPLAY_FILE_DIALOG_H__

#include "ThunderDialog.h"

#include <SexyAppFramework/Common.h>
#include <SexyAppFramework/DialogListener.h>
#include <SexyAppFramework/EditListener.h>
#include <SexyAppFramework/EditWidget.h>
#include <SexyAppFramework/KeyCodes.h>
#include <SexyAppFramework/ListListener.h>
#include <string>
#include <vector>

class MyReplayEdit;

namespace Sexy
{

class Board;
class Graphics;
class ListWidget;
class ScrollbarWidget;
class ThunderFrame;
class ThunderButton;
class ThunderCheckbox;
class ThunderballApp;

class ReplayFileDialog : public ThunderDialog, EditListener, DialogListener, ListListener, CheckboxListener {
public:
	class FileInfo {
	public:
		// FUNCTION: POPCAPGAME1 0x0049ccb0
		bool operator<(const FileInfo& other) const {
			if (mSortByTime) {
				return CompareFileTime(&mFileTime, &other.mFileTime) < 0;
			}
			else {
				return mFileName < other.mFileName;
			}
		}

		static bool mSortByTime;

		std::string mFileName; // +0x0
		bool mUnk0x18;
		FILETIME mFileTime; // +0x1c
	};

	ThunderballApp* mApp; // +0x188
	Board* mBoard;        // +0x18c
	std::vector<FileInfo*> mUnk0x190;
	bool mUnk0x1a0;
	bool mUnk0x1a1;
	bool mUnk0x1a2;
	int mUnk0x1a4;
	MyReplayEdit* mUnk0x1a8;
	ListWidget* mUnk0x1ac;
	ScrollbarWidget* mUnk0x1b0;
	ThunderFrame* mUnk0x1b4;
	ThunderButton* mUnk0x1b8;
	ThunderButton* mUnk0x1bc;
	ThunderButton* mUnk0x1c0;
	ThunderCheckbox* mUnk0x1c4;
	int mUnk0x1c8;
	std::string mUnk0x1cc;

	ReplayFileDialog(Board* theBoard, bool param_2, int param_3, bool param_4);
	virtual ~ReplayFileDialog();

	bool LoadFile(const std::string& theFileName);
	void KillDialog();
	void RepositionDialog(ThunderDialog* theDialog);
	void Repopulate();
	void SyncSelect(bool param_1);
	void SyncSelName();
	std::string GetSelFile();
	void SaveFile(const std::string& theFileName);
	bool HandleYes(bool param_1);
	void PopulateFileList();
	void GetFileInfo();
	void FinishDeleteFile();
	bool FinishRenameFile();

	virtual void CheckboxChecked(int theId, bool checked);

	virtual void DialogButtonDepress(int theDialogId, int theButtonId);

	virtual void EditWidgetText(int theId, const std::string& theText);
	virtual bool AllowChar(int theId, char theChar);

	virtual void ListClicked(int theId, int theIdx, int theClickCount);

	virtual void ButtonDepress(int theId);

	virtual void AddedToManager(WidgetManager* theWidgetManager);
	virtual void RemovedFromManager(WidgetManager* theWidgetManager);
	virtual void Update();
	virtual void Draw(Graphics* g);
	virtual void Resize(int theX, int theY, int theWidth, int theHeight);
	virtual int GetPreferredHeight(int theWidth);
};

} // namespace Sexy

class MyReplayEdit : public Sexy::EditWidget {
public:
	Sexy::ReplayFileDialog* mReplayFileDialog; // +0x124
	bool mUnk0x128;
	bool mUnk0x129;

	inline MyReplayEdit(int theId, Sexy::EditListener* theListener) : EditWidget(theId, theListener) {}
	virtual ~MyReplayEdit();

	virtual void MouseDown(int x, int y, int theClickCount);
	virtual void MouseUp(int x, int y, int theClickCount);
	virtual void MouseDrag(int x, int y);
	virtual void MouseWheel(int theDelta);
	virtual void Update();
	virtual void GotFocus();
	virtual void LostFocus();
	virtual void KeyChar(SexyChar theChar);
	virtual void KeyDown(Sexy::KeyCode theKey);
};

#endif
