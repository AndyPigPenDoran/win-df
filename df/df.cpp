// df.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <Windows.h>
#include <Winnetwk.h>
#include <vector>
#include "argparse.h"

#pragma comment(lib, "Mpr.lib")

struct net_drives {
	std::string local;
	std::string remote;
};

bool human_readable = false;

std::string show_info(const std::string& drive, const std::string& shareName) {
	std::string rootPath = drive + ":\\";
	if (!shareName.empty()) {
		rootPath = shareName + "\\";
	}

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

std::string get_drive_share(const std::string& drive, const net_drives* all_net_drives, int nd_count) {
	for (int i = 0; i < nd_count; i++) {
		std::string test_drive = drive + ":";

		if (all_net_drives[i].local == test_drive) {
			return all_net_drives[i].remote;
		}
	}
	return "";
}

void process_drives(const std::string& drive) {

	HANDLE hEnum;
	net_drives all_net_drives[26];
	int nd_count = 0;

	if (WNetOpenEnum(RESOURCE_CONNECTED, RESOURCETYPE_ANY, RESOURCEUSAGE_CONNECTABLE, NULL, &hEnum) == NO_ERROR) {
		BYTE ucBuffer[0x4000];

		for (;;) {
			DWORD dwCount = -1, dwBufferSize = sizeof(ucBuffer);
			int enum_rc = WNetEnumResource(hEnum, &dwCount, ucBuffer, &dwBufferSize);

			if (enum_rc == NO_ERROR) {
				DWORD dwIdx;
				NETRESOURCE* lpNr = (NETRESOURCE*)ucBuffer;

				for (dwIdx = 0; dwIdx < dwCount; dwIdx++) {
					NETRESOURCE* lpItem = &lpNr[dwIdx];
					std::wstring ws(lpItem->lpRemoteName);
					std::string shareName = std::string(ws.begin(), ws.end());
					std::wstring wsLocal(lpItem->lpLocalName); // ? lpItem->lpLocalName : L"");
					std::string localName = std::string(wsLocal.begin(), wsLocal.end());
					net_drives nd;
					nd.local = localName;
					nd.remote = shareName;
					all_net_drives[nd_count] = nd;
					nd_count++;
				}

				continue;
			}

			break;
		}

		int dummy = WNetCloseEnum(hEnum);
	}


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
			std::string share = get_drive_share(thisDrive, all_net_drives, nd_count);
			std::string output = show_info(thisDrive, share);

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

