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

ApiVerionsBody getApiVersionsBody(const Header &mh) {

  ApiVerionsBody body{};

  if (mh.request_api_version < 0 || mh.request_api_version > 4) {
    std::cout << "ERROR" << "\n";
    body.error = htons(35);
  }

  ApiKey key{};
  key.api_key = htons(18);
  key.min_version = 0;
  key.max_version = htons(4);
  key.tag = 0;

  body.apiKeys.push_back(std::move(key));
  body.throttle_time_ms = 0;

  std::cout << body.error << " error" << "\n";
  return body;
}

void transformToMessage(const ApiVerionsBody &body, Writer &w) {
  put16(w, body.error);
  put8(w, body.apiKeys.size() + 1);
  for (auto &apiKeyEl : body.apiKeys) {
    put16(w, apiKeyEl.api_key);
    put16(w, apiKeyEl.min_version);
    put16(w, apiKeyEl.max_version);
    put8(w, apiKeyEl.tag); // TODO this is supposed to be variable
  }
  put32(w, body.throttle_time_ms);
  put8(w, body.tag);
}

// todo
void putApiVersionsBody(const Header &mh, Writer &w) {

  auto apiBody = getApiVersionsBody(mh);
  transformToMessage(apiBody, w);
}
