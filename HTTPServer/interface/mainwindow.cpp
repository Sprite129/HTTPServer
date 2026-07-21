#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "server.h"
#include <qfiledialog.h>
#include <qdir.h>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
	ui->setupUi(this);

	connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::onStartServerClicked);
	connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::onStopServerClicked);
	connect(ui->addFilesButton, &QPushButton::clicked, this, &MainWindow::onOpenFileClicked);
}

void MainWindow::onStartServerClicked()
{
	serverActive.store(true);

	bool useSoMaxConn = ui->allowMaxConn->isChecked();

	int maxConnections = useSoMaxConn ? NULL : ui->maxConnInput->value();
	int port = ui->portInput->value();
	int timeOut = ui->timeoutInput->value();

	ui->portInput->setDisabled(true);
	ui->timeoutInput->setDisabled(true);
	ui->maxConnInput->setDisabled(true);
	ui->allowMaxConn->setDisabled(true);
	ui->startButton->setDisabled(true);
	ui->addFilesButton->setDisabled(true);

	logicThread = std::thread([this, port, timeOut, maxConnections]() {
		try
		{
			Server server(timeOut, maxConnections);

			connect(&server, &Server::consoleOutput, ui->textEdit, &QTextEdit::append);

			server.init(port);
			
			while (serverActive)
			{
				server.acceptConnections();
			}
		}
		catch (std::runtime_error err)
		{
			QString errMessage = QString::fromUtf8(err.what());
			QMetaObject::invokeMethod(ui->textEdit, "append", Qt::QueuedConnection, Q_ARG(QString, errMessage));
			return;
		}
		});
}

void MainWindow::onStopServerClicked()
{
	//ui->textEdit->append("Stopping the server...\n");
	serverActive.store(false);

	if (logicThread.joinable())
	{
		logicThread.join();
	}

	ui->portInput->setDisabled(false);
	ui->timeoutInput->setDisabled(false);
	ui->maxConnInput->setDisabled(false);
	ui->allowMaxConn->setDisabled(false);
	ui->startButton->setDisabled(false);
	ui->addFilesButton->setDisabled(false);
}

void MainWindow::onOpenFileClicked()
{
	QStringList filesToCopy = QFileDialog::getOpenFileNames(this, "Select files to host", QDir::homePath(), "Web Files (*.html *.css *.js)");

	if (filesToCopy.isEmpty())
	{
		ui->textEdit->append("No valid files selected (Or selection cancelled).\n");
		return;
	}

	QString appDir = QCoreApplication::applicationDirPath();

	for (const QString& fileToCopy : filesToCopy)
	{
		QFileInfo fileInfo(fileToCopy);

		QString fileName = fileInfo.fileName();
		QString fileFormat = fileInfo.suffix();

		std::string filePath;

		try
		{
			filePath = filePaths.at(fileFormat.toLower().toStdString());
		}
		catch (std::out_of_range)
		{
			ui->textEdit->append("Not a valid file: " + fileName + "\n");
			continue;
		}
		
		QDir targetDestination(appDir + "/" + QString::fromStdString(filePath));
		if (!targetDestination.exists())
		{
			targetDestination.mkpath(".");
		}

		QString destinationPath = targetDestination.filePath(fileName);
		if (QFile::exists(destinationPath))
		{
			ui->textEdit->append("File " + fileName + " already exists.\n");
			continue;
		}

		if (QFile::copy(fileToCopy, destinationPath))
		{
			ui->textEdit->append("File " + fileName + " uploaded succesfully!\n");
			continue;
		}
		else
		{
			ui->textEdit->append("Error while copying file " + fileName + "\n");
			continue;
		}
	}
}

MainWindow::~MainWindow()
{
	serverActive.store(false);

	if (logicThread.joinable())
	{
		logicThread.join();
	}

	delete ui;
}