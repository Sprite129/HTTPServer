#pragma once
#include <qmainwindow.h>
#include <thread>
#include <atomic>
#include <map>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
	Q_OBJECT

public:
	explicit MainWindow(QWidget* parent = nullptr);
	~MainWindow();

private slots:
	void onStartServerClicked();
	void onStopServerClicked();
	void onOpenFileClicked();

private:
	Ui::MainWindow* ui;

	std::thread logicThread;
	std::atomic<bool> serverActive;

	std::map<std::string, std::string> filePaths = { {"html", "html/"}, {"css", "css/"}, {"js", "javascript/"} };
};