#include "argparse.h"

std::string get_arg_value(const char* arg_name, int argc, char* argv[]) {
	for (int i = 1; i < argc; ++i) {
		if (std::string(argv[i]) == arg_name && i + 1 < argc) {
			return argv[i + 1];
		}
	}
	return "";
}

bool has_arg(const char* arg_name, int argc, char* argv[]) {
	for (int i = 1; i < argc; ++i) {
		if (std::string(argv[i]) == arg_name) {
			return true;
		}
	}
	return false;
}