#pragma once

#include "threadPool.h"
#include <string>
#include <qobject.h>

class Server : public QObject
{
	Q_OBJECT
private:
	int serverSocket;
	int maxConnections;
	int connectionTimeOut = 2;
	ThreadPool pool;

	std::string generateResponseMessage(std::string content, std::string contentType, bool isSuccess);
	
	void recieveAndSendResponse(const int& clientSocket);

	void manageConnections();


public:
	Server(int connectionTimeOut, int maxConnections);

	Server(int connectionTimeOut);

	Server();

	void init(const int& port);

	void acceptConnections();

	~Server();

signals:
	void consoleOutput(const QString& newMessage);
};