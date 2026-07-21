// HTTPServer.cpp : Defines the entry point for the application.
//

#include "HTTPServer.h"

//std::atomic<bool> serverActive = true;
//
//void stopServer(int sig)
//{
//	serverActive.store(false);
//}
//
//void runServer()
//{
//	signal(SIGINT, stopServer);
//
//	try
//	{
//		Server server(8080);
//
//		while (serverActive)
//		{
//			server.acceptConnections();
//		}
//	}
//	catch (std::runtime_error err)
//	{
//		std::cout << "Failed to initialize the server\n";
//		std::cerr << err.what() << std::endl;
//		return;
//	}
//}

int main(int argc, char* argv[])
{
	QApplication a(argc, argv);

	MainWindow window;
	window.show();

	return a.exec();
}
	