// df.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <Windows.h>
#include "argparse.h"

bool drive_present(const std::string& drive) {
	DWORD drives = 2048;
	char lpBuffer[2048];
	DWORD test;
	test = GetLogicalDriveStringsA(drives, (LPSTR)lpBuffer);
	int idx = 0;
	while (lpBuffer[idx] != NULL) {
		std::string thisDrive = lpBuffer + idx;
		thisDrive = thisDrive[0];
		if (thisDrive == drive) {
			return true;
		}
		idx += strlen(lpBuffer + idx) + 1;
	}
	return false;
}

void show_info(const std::string& drive) {
	std::string rootPath = drive + ":\\";
	ULARGE_INTEGER freeBytesAvailable;
	ULARGE_INTEGER totalNumberOfBytes;
	ULARGE_INTEGER totalNumberOfFreeBytes;
	BOOL result = GetDiskFreeSpaceExA(rootPath.c_str(), &freeBytesAvailable, &totalNumberOfBytes, &totalNumberOfFreeBytes);
	if (result) {
		std::cout << "Drive: " << drive << "\n";
		std::cout << "Total space: " << totalNumberOfBytes.QuadPart / (1024 * 1024) << " MB\n";
		std::cout << "Free space: " << totalNumberOfFreeBytes.QuadPart / (1024 * 1024) << " MB\n";
	}
	else {
		std::cout << "Error getting disk space for drive " << drive << "\n";
	}
}

int main(int argc, char* argv[])
{
    std::cout << "Hello World!\n";
    // std::cout << "argc: " << argc << "\n";

	if (has_arg("--help", argc, argv) || has_arg("-h", argc, argv)) {
		std::cout << "Usage: df [options]\n";
		std::cout << "Options:\n";
		std::cout << "  --help        Show this help message\n";
		std::cout << "  -d <device>   Specify a disk drive or mount point\n";
		return 0;
	}

	std::string device = get_arg_value("-d", argc, argv);

	if (!device.empty()) {
		// Make string upper case
		std::transform(device.begin(), device.end(), device.begin(), ::toupper);
		// Take the first character - currently only looking at disk drives
		device = device[0];

		if (!drive_present(device)) {
			std::cout << "Error: Device " << device << " not found.\n";
			return 1;
		}
		std::cout << "Device specified: " << device << "\n";
	}
	else {
		std::cout << "Checking all devices.\n";
	}

	show_info(device);
	return 0;
}

