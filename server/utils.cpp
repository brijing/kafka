#include "utils.h"
#include "apiVersionsUtils.h"

void put8(Writer &w, char val) {
  memcpy(w.buff + w.len, &val, 1);
  w.len += 1;
}

void put16(Writer &w, uint16_t val) {
  memcpy(w.buff + w.len, &val, 2);
  w.len += 2;
};

void put32(Writer &w, uint32_t val) {
  memcpy(w.buff + w.len, &val, 4);
  w.len += 4;
};

void putHeader(const Header &mh, Writer &w) {

  put32(w, mh.correlation_id); // should come in network endian
}

void putBody(const Header &mh, char *request, Writer &w) {
  switch (mh.request_api_key) {
  case 18: {
    putApiVersionsBody(mh, w);
    break;
  }
  }
}

void putSize(const Header &mh, Writer &w) {
  uint32_t curSize = htonl(w.len - 4);
  memcpy(w.buff, &curSize, 4);
}
