#include "esphome.h"
#include "esp_spiffs.h"
#include "mbedtls/base64.h"

class Base64ImageWriter : public Component {
 public:
  void setup() override {
    // Mount SPIFFS
    esp_vfs_spiffs_conf_t conf = {
      .base_path = "/spiffs",
      .partition_label = NULL,
      .max_files = 5,
      .format_if_mount_failed = true
    };
    esp_vfs_spiffs_register(&conf);
  }

  void write_base64_image(const std::string &base64_data, const std::string &filepath) {
    size_t decoded_len = 0;
    std::vector<uint8_t> decoded(base64_data.size()); // Allocate enough space
    int ret = mbedtls_base64_decode(decoded.data(), decoded.size(), &decoded_len,
                                    (const unsigned char *)base64_data.data(), base64_data.size());
    if (ret != 0) {
      ESP_LOGE("Base64ImageWriter", "Base64 decode failed");
      return;
    }
    FILE *f = fopen(filepath.c_str(), "wb");
    if (!f) {
      ESP_LOGE("Base64ImageWriter", "Failed to open file for writing");
      return;
    }
    fwrite(decoded.data(), 1, decoded_len, f);
    fclose(f);
    ESP_LOGI("Base64ImageWriter", "Image written to %s", filepath.c_str());
  }
};