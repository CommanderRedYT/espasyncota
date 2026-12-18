#pragma once

// system includes
#include <expected>
#include <map>
#include <optional>
#include <string>

// esp-idf includes
#include <esp_app_desc.h>
#include <esp_http_client.h>

// 3rdparty lib includes
#include <cpptypesafeenum.h>
#include <espchrono.h>
#include <taskutils.h>
#include <wrappers/event_group.h>

#define OtaCloudUpdateStatusValues(x) \
    x(Idle) \
    x(Updating) \
    x(Failed) \
    x(Succeeded) \
    x(NotReady) \
    x(Verifying)
DECLARE_TYPESAFE_ENUM(OtaCloudUpdateStatus, : uint8_t, OtaCloudUpdateStatusValues)

class EspAsyncOta
{
public:
    explicit EspAsyncOta(const char *taskName="asyncOtaTask", uint32_t stackSize=4096, espcpputils::CoreAffinity coreAffinity=espcpputils::CoreAffinity::Core1);
    ~EspAsyncOta();

    std::expected<void, std::string> startTask();
    std::expected<void, std::string> endTask();

    [[nodiscard]] int progress() const { return m_progress; }
    [[nodiscard]] std::optional<int> totalSize() const { return m_totalSize; }
    void setTotalSize(int totalSize) { m_totalSize = totalSize; }
    [[nodiscard]] const std::string &message() const { return m_message; }
    [[nodiscard]] const std::optional<esp_app_desc_t> &appDesc() const { return m_appDesc; }
    [[nodiscard]] OtaCloudUpdateStatus status() const;
    std::expected<void, std::string> trigger(std::string_view url, std::string_view cert_pem, bool use_global_ca,
                                             std::string_view client_key, std::string_view client_cert, const std::map<std::string, std::string> &requestHeaders, int buffer_size = DEFAULT_HTTP_BUF_SIZE);
    std::expected<void, std::string> trigger(const std::string_view url, const std::string_view cert_pem, const bool use_global_ca,
                                             const std::string_view client_key, const std::string_view client_cert, const int buffer_size = DEFAULT_HTTP_BUF_SIZE)
    {
        return trigger(url, cert_pem, use_global_ca, client_key, client_cert, {}, buffer_size);
    }
    std::expected<void, std::string> abort();

    void update();

private:
    static void otaTask(void *arg);
    void otaTask();

    const char * const m_taskName;
    const uint32_t m_stackSize;
    const espcpputils::CoreAffinity m_coreAffinity;

    int m_progress{};
    std::optional<int> m_totalSize;
    std::string m_message;
    std::optional<esp_app_desc_t> m_appDesc;

    espcpputils::event_group m_eventGroup;
    TaskHandle_t m_taskHandle{};

    std::optional<espchrono::millis_clock::time_point> m_finishedTs;
    std::optional<espchrono::millis_clock::time_point> m_lastInfo;

    std::string m_url;
    std::string_view m_cert_pem;
    bool m_use_global_ca{};
    std::string_view m_client_key;
    std::string_view m_client_cert;
    int m_buffer_size{DEFAULT_HTTP_BUF_SIZE};

    std::map<std::string, std::string> m_requestHeaders;
};

