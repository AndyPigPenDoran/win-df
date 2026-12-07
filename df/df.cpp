// df.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <Windows.h>
#include "argparse.h"

bool human_readable = false;

std::string show_info(const std::string& drive) {
	std::string rootPath = drive + ":\\";
	int mb_gb = (1024 * 1024);
	std::string MB_GB = "M";

	if (human_readable) {
		mb_gb = (1024 * 1024 * 1024);
		MB_GB = "G";
	}

	ULARGE_INTEGER freeBytesAvailable;
	ULARGE_INTEGER totalNumberOfBytes;
	ULARGE_INTEGER totalNumberOfFreeBytes;
	BOOL result = GetDiskFreeSpaceExA(rootPath.c_str(), &freeBytesAvailable, &totalNumberOfBytes, &totalNumberOfFreeBytes);
	if (result) {
		std::string data = drive + "\t\t" + std::to_string(totalNumberOfBytes.QuadPart / mb_gb) + MB_GB +"\t" +
			std::to_string((totalNumberOfBytes.QuadPart - totalNumberOfFreeBytes.QuadPart) / (mb_gb)) + MB_GB + "\t" +
			std::to_string(totalNumberOfFreeBytes.QuadPart / (mb_gb)) + MB_GB + "\t" +
			std::to_string((totalNumberOfBytes.QuadPart - totalNumberOfFreeBytes.QuadPart) * 100 / totalNumberOfBytes.QuadPart) + "%\t" +
			rootPath;
		return data;
	}
	else {
		std::cout << "Error getting disk space for drive " << drive << "\n";
		return "";
	}
}

void process_drives(const std::string& drive) {
	DWORD drives = 2048;
	char lpBuffer[2048];
	DWORD test;
	test = GetLogicalDriveStringsA(drives, (LPSTR)lpBuffer);
	int idx = 0;
	std::string all_disks[26];
	int drive_count = 0;

	while (lpBuffer[idx] != NULL) {
		std::string thisDrive = lpBuffer + idx;
		thisDrive = thisDrive[0];
		if (thisDrive == drive || drive == "*") {
			std::string output = show_info(thisDrive);

			if (!output.empty()) {
				all_disks[drive_count] = output;
				drive_count++;
			}
		}
		idx += strlen(lpBuffer + idx) + 1;
	}

	if (drive_count > 0) {
		std::cout << "\nFilesystem\tSize\tUsed\tAvail\tUse%\tMounted on\n";
		for (int i = 0; i < drive_count; i++) {
			std::cout << all_disks[i] << "\n";
		}
	}
	else {
		std::cout << "No drives found.\n";
	}
}

int main(int argc, char* argv[])
{

	if (has_arg("--help", argc, argv) || has_arg("-h", argc, argv)) {
		std::cout << "Usage: df [options]\n";
		std::cout << "Options:\n";
		std::cout << "  --help        Show this help message\n";
		std::cout << "  -d <device>   Specify a disk drive or mount point\n";
		std::cout << "  -g            Show sizes in gigabytes instead of megabytes\n";
		return 0;
	}


	std::string device = get_arg_value("-d", argc, argv);
	human_readable = has_arg("-g", argc, argv);

	if (!device.empty()) {
		// Make string upper case
		std::transform(device.begin(), device.end(), device.begin(), ::toupper);
		// Take the first character - currently only looking at disk drives
		device = device[0];

		std::cout << "Device specified: " << device << "\n";
		process_drives(device);
	}
	else {
		std::cout << "Checking all devices.\n";
		process_drives("*");
	}

	return 0;
}

