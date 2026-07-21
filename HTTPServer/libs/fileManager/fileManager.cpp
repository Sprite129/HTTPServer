#include "fileManager.h"
#include <stdexcept>
#include <string>
#include <map>
#include <fstream>
#include <iostream>
#include <sstream>

namespace
{
	const std::map<std::string, std::string> FILE_TYPE_PATH_CODING =
	{
		{"html", "html"},
		{"css", "css"},
		{"js", "javascript"},
	};

	const std::string DEFAULT_FILE_TYPE_HTML = "html";
	const std::string DEFAULT_FILE_TYPE_PLAIN = "plain";

	const std::string DEFAULT_ERROR_MESSAGE = "Not Found";
	const std::string DEFAULT_ERROR_PAGE = "etc/index.html";
	const std::string DEFAULT_PATH_HTML = "etc/home.html";

	std::string getFilePath(std::string request, std::string& contentType)
	{
		int firstSpace = request.find(' ');
		if (firstSpace == std::string::npos)
		{
			throw std::runtime_error("Invalid request");
		}

		int secondSpace = request.find(' ', firstSpace + 1);
		if (secondSpace == std::string::npos)
		{
			throw std::runtime_error("Invalid request");
		}

		std::string initialPath = request.substr(firstSpace + 2, secondSpace - firstSpace - 2);
		if (initialPath.empty() || initialPath == " ")
		{
			contentType = DEFAULT_FILE_TYPE_HTML;
			return DEFAULT_PATH_HTML;
		}

		int fileTypeIndex = initialPath.find(".");

		std::string fileTypeExtension = initialPath.substr(fileTypeIndex + 1);
		std::string tempFileType;

		try
		{
			tempFileType = FILE_TYPE_PATH_CODING.at(fileTypeExtension);
		}
		catch (std::out_of_range)
		{
			contentType = DEFAULT_FILE_TYPE_PLAIN;
			return "";
		}

		contentType = tempFileType;
		return tempFileType + "/" + initialPath;
	}

	bool getFileContentsIfExists(std::string& documentBuffer, const std::string& path)
	{
		std::fstream fileToRead;
		documentBuffer = "";

		fileToRead.open(path, std::ios::in);
		if (fileToRead.is_open())
		{
			std::ostringstream stringStream;
			stringStream << fileToRead.rdbuf();

			documentBuffer = stringStream.str();
			fileToRead.close();

			return true;
		}
		else
		{
			return false;
		}
	}
}

namespace fm
{
	bool readFile(std::string request, std::string& returnData, std::string& contentType)
	{
		bool success = true;

		std::string documentContents ;
		std::string path;
		
		try
		{
			path = getFilePath(request, contentType);
		}
		catch (std::runtime_error)
		{
			//Write exceptions to console later
			returnData = DEFAULT_ERROR_MESSAGE;
			contentType = DEFAULT_FILE_TYPE_PLAIN;
			return false;
		}

		if (!getFileContentsIfExists(documentContents, path))
		{
			success = false;
			if (contentType == DEFAULT_FILE_TYPE_HTML)
			{
				getFileContentsIfExists(documentContents, DEFAULT_ERROR_PAGE);
				contentType = DEFAULT_FILE_TYPE_HTML;
			}
			else
			{
				documentContents = DEFAULT_ERROR_MESSAGE;
			}
		}

		returnData = documentContents;
		return success;
	}
}