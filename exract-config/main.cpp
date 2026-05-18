#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

#include <thread>
#include <chrono>

#include "nlohmann/json.hpp"   // or: #include <nlohmann/json.hpp>

class ConfigJson {
public:
	using json = nlohmann::json;

	// 用文件路径构造并加载
	explicit ConfigJson(const std::string& path) {
		load(path);
	}

	// 默认构造：之后可 load()
	ConfigJson() {}

	void load(const std::string& path) {
		std::ifstream ifs(path.c_str(), std::ios::in);
		if (!ifs.is_open()) {
			throw std::runtime_error("Failed to open file: " + path);
		}
		ifs >> root_;
		if (!root_.is_object()) {
			throw std::runtime_error("Root is not a JSON object.");
		}
	}

	// 允许 cfg["a"]["b"]["c"] 链式索引
	class Node {
	public:
		Node(const json* p, std::string path) : p_(p), path_(std::move(path)) {}

		Node operator[](const std::string& key) const {
			if (!p_) {
				throw std::runtime_error("Null node at path: " + path_);
			}
			if (!p_->is_object()) {
				throw std::runtime_error("Not an object at path: " + path_ + " (cannot index key: " + key + ")");
			}

			json::const_iterator it = p_->find(key);
			if (it == p_->end()) {
				throw std::runtime_error("Key not found: " + path_ + "." + key);
			}

			const json* child = &it.value();
			return Node(child, path_ + "." + key);
		}

		// 显式取 string
		std::string asString() const {
			ensureString();
			return p_->get<std::string>();
		}

		// 允许：std::string s = cfg["..."]["..."];
		operator std::string() const {
			return asString();
		}

		// 可选：提供只读访问 json（不建议滥用）
		const json& asJson() const {
			if (!p_) throw std::runtime_error("Null node at path: " + path_);
			return *p_;
		}

	private:
		void ensureString() const {
			if (!p_) {
				throw std::runtime_error("Null node at path: " + path_);
			}
			if (!p_->is_string()) {
				throw std::runtime_error("Target is not a string at path: " + path_);
			}
		}

		const json* p_ = nullptr;
		std::string path_;
	};

	Node operator[](const std::string& key) const {
		return Node(&root_, "$")[key]; // 从根开始，路径用 $ 表示
	}

	const json& root() const { return root_; }

private:
	json root_;
};

// --------------------- 示例用法 ---------------------
int main() {

// 	std::cerr << "中文字符\n";
// 	return 1;

	try {
		ConfigJson cfg("E:/code/vue/wlx_to_manual/src/wlx_manual_unified/db_configs/winlong_generate_config.json");

		// 直接链式索引，拿到 std::string
		std::string project_file_path = cfg["projectConfig"]["projectFilePath"];
		std::string full_path = cfg["baseConfig"]["fullPath"];
		std::string isEncrypted = cfg["baseConfig"]["isEncrypted"];
		std::string password = cfg["baseConfig"]["password"];

		std::cout << "projectFilePath = " << project_file_path << "\n";
		std::cout << "fullPath        = " << full_path << "\n";
		std::cout << "isEncrypted        = " << isEncrypted << "\n";
		std::cout << "password        = " << password << "\n";

// 		std::cout << "开始暂停..." << std::endl;

		std::this_thread::sleep_for(std::chrono::seconds(20));

// 		std::cout << "暂停结束" << std::endl;

		// performanceStates -> takeoff / climb 等 -> 取某个字段字符串
		// 把 "weight" 换成你 JSON 里 takeoff 真实存在的字段名即可
		// std::string takeoffWeight = cfg["performanceStates"]["takeoff"]["weight"];
		// std::cout << "takeoff.weight  = " << takeoffWeight << "\n";

		// 如果你想遍历 takeoff 下所有键值（并打印字符串项）
		const auto& takeoff_obj = cfg["performanceStates"]["takeoff"].asJson();
		if (takeoff_obj.is_object()) {
// 			std::cout << "\n== performanceStates.takeoff ==\n";
// 			for (auto it = takeoffObj.begin(); it != takeoffObj.end(); ++it) {
// 				if (it.value().is_string()) {
// 					std::cout << "  " << it.key() << " = " << it.value().get<std::string>() << "\n";
// 				}
// 			}
			std::string weight =  takeoff_obj["weight"];
			std::string height =  takeoff_obj["height"];
			std::string temperature =  takeoff_obj["temperature"];
			std::string wind =  takeoff_obj["wind"];
			std::string slope =  takeoff_obj["slope"];

		}

		return 0;
	}
	catch (const std::exception& e) {
		std::cerr << "ERROR: " << e.what() << "\n";
		return 1;
	}
}