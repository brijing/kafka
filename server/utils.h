#pragma once
#include <iostream>

struct Writer {

  int len;
  char buff[1024];
};

void put8(Writer &w, char val);
void put16(Writer &w, uint16_t val);
void put32(Writer &w, uint32_t val);

struct Header {
  uint16_t request_api_key;
  uint16_t request_api_version;
  uint32_t correlation_id;
};
void putBody(const Header &mh, char *request, Writer &w);
void putHeader(const Header &mh, Writer &w);
void putSize(const Header &mh, Writer &w);
