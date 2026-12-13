#include "apiVersionsUtils.h"
#include "utils.h"

struct ApiKey {
  uint16_t api_key;
  uint16_t min_version;
  uint16_t max_version;
  char tag; //??
};

struct ApiVerionsBody {
  int16_t error;
  std::vector<ApiKey> apiKeys;
  uint32_t throttle_time_ms;
  char tag; //??
};

ApiVerionsBody getApiVersionsBody(Header &mh) {

  ApiVerionsBody body{};

  if (mh.request_api_version < 0 || mh.request_api_version > 4) {
    body.error = htons(35);
  }

  ApiKey key{};
  key.api_key = htons(18);
  key.min_version = 0;
  key.max_version = htons(4);
  key.tag = 0;

  body.apiKeys.push_back(std::move(key));
  body.throttle_time_ms = 0;

  return body;
}

// todo
void putApiVersionsBody(const Header &mh, Writer &w) { std::cout << "da"; }
