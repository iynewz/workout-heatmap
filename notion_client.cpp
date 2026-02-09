#include <cpr/cpr.h>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
std::string require_env(const char *key) {
  const char *v = std::getenv(key);
  if (!v) {
    std::cerr << "Missing env: " << key << "\n";
    std::exit(1);
  }
  return std::string(v);
}
int main() {
  auto token = require_env("NOTION_TOKEN");
  auto database_id = require_env("NOTION_DATABASE_ID");
  const std::string url =
      "https://api.notion.com/v1/databases/" + database_id + "/query";

  cpr::Response r = cpr::Post(cpr::Url{url},
                              cpr::Header{{"Authorization", "Bearer " + token},
                                          {"Notion-Version", "2022-06-28"},
                                          {"Content-Type", "application/json"}},
                              cpr::Body{"{}"} // 空查询
  );

  if (r.status_code != 200) {
    std::cerr << "Failed to fetch data. Status: " << r.status_code << "\n";
    return 1;
  }

  // 保存 JSON
  std::ofstream ofs("workout_data.json");
  ofs << r.text;
  ofs.close();

  std::cout << "JSON saved to workout_data.json\n";
  return 0;
}