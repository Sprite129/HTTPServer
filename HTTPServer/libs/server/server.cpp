#include "server.h"
#include "fileManager.h"
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>
#include <functional>

Server::Server(int connectionTimeOut, int maxConnections)
{
	this->maxConnections = maxConnections == NULL ? SOMAXCONN : maxConnections;
	this->connectionTimeOut = connectionTimeOut;
}

Server::Server(int connectionTimeOut)
{
	this->maxConnections = SOMAXCONN;
	this->connectionTimeOut = connectionTimeOut;
}

Server::Server()
{
	this->maxConnections = SOMAXCONN;
}

void Server::init(const int& port)
{
	struct sockaddr_in serverAddress;
	serverSocket = socket(AF_INET, SOCK_STREAM, 0);

	if (serverSocket < 0)
	{
		throw std::runtime_error("Failed to initialize a socket. Port may be taken");
	}

	int reuseFlag = 1;
	if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &reuseFlag, sizeof(reuseFlag)) < 0)
	{
		throw std::runtime_error("Failed to set SO_REUSEADDR on socket");
	}

	memset(&serverAddress, 0, sizeof(serverAddress));
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_addr.s_addr = htonl(INADDR_ANY);
	serverAddress.sin_port = htons(port);

	if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1)
	{
		throw std::runtime_error("Failed to bind address to the socket");
	}

	if (fcntl(serverSocket, F_SETFL, O_NONBLOCK) < 0)
	{
		throw std::runtime_error("Failed to set socket to a non-blocking mode");
	}

	if (listen(serverSocket, maxConnections) == -1)
	{
		throw std::runtime_error("Failed to start listening");
	}

	QString message = "Server listening on port: " + QString::number(port) + ". Timeout is: " + QString::number(connectionTimeOut) + ". Max connections: " + QString::number(maxConnections) + "\n";
	emit consoleOutput(message);
}

std::string Server::generateResponseMessage(std::string content, std::string contentType, bool isSuccess)
{
	std::string response = isSuccess ? "HTTP/1.1 200 OK\r\n" : "HTTP/1.1 404 Not Found\r\n";
	response.append("Content-Type: text/" + contentType + "\r\nContent-Length: " + std::to_string(content.size()) + "\r\nConnection: close\r\n\r\n" + content);

	return response;
}

void Server::recieveAndSendResponse(const int& clientSocket)
{
	struct timeval tv;
	tv.tv_sec = (long)connectionTimeOut;
	tv.tv_usec = 0;

	//Setting timeout
	setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof(tv));

	char buffer[3001] = { 0 };

	int bytesRecieved = recv(clientSocket, buffer, 3000, 0);
	if (bytesRecieved <= 0)
	{
		emit consoleOutput("Error while reading or disconnect\n");

		close(clientSocket);
		return;
	}

	std::string requestStr(buffer);
	std::string content;
	std::string contentType;

	bool isSuccessfulRead = fm::readFile(requestStr, content, contentType);

	std::string message = generateResponseMessage(content, contentType, isSuccessfulRead);
	send(clientSocket, message.c_str(), message.size(), 0);

	close(clientSocket);
}

void Server::manageConnections()
{
	struct sockaddr_in clientAddress;
	socklen_t clientAddressLength = sizeof(clientAddress);

	int clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressLength);
	if (clientSocket < 0)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
		{
			//try again condition
			return;
		}

		emit consoleOutput("Accept failed\n");
		return;
	}

	QString message = "Connection accepted from " + QString::fromUtf8(inet_ntoa(clientAddress.sin_addr)) + ":" + QString::number(ntohs(clientAddress.sin_port)) + "\n";
	emit consoleOutput(message);
	
	pool.enqueue([this, clientSocket] { recieveAndSendResponse(clientSocket); });
}

void Server::acceptConnections()
{
	struct pollfd socketPoll;
	memset(&socketPoll, 0, sizeof(socketPoll));

	socketPoll.fd = serverSocket;
	socketPoll.events = POLLIN;

	if (poll(&socketPoll, 1, 100) > 0)
	{
		manageConnections();
	}
	else
	{
		return;
	}
}

Server::~Server()
{
	close(serverSocket);
	emit consoleOutput("Server is stopped\n");
}