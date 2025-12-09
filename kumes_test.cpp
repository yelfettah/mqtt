#include <mosquitto.h>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

// ==========================
//  KÜMES JSON VERİLERİ
// ==========================

// --- MEHMET KÜMES JSON ---
std::string MehmetJson(int seq)
{
    return "{"
           "\"DeviceId\":\"Mehmet_Kumes\","
           "\"seq\":" + std::to_string(seq) + ","
           "\"temp1\":25,"
           "\"hum1\":55"
           "\"rssi\":-130"
           "}";
}

// --- FETTAH KÜMES JSON ---
std::string FettahJson(int seq)
{
    return "{"
           "\"DeviceId\":\"Fettah_Kumes\","
           "\"seq\":" + std::to_string(seq) + ","
           "\"temp1\":27,"
           "\"hum1\":60"
           "\"rssi\":0"
           "}";
}

// --- YEL KÜMES JSON ---
std::string YelJson(int seq)
{
    return "{"
           "\"DeviceId\":\"Yel_Kumes\","
           "\"seq\":" + std::to_string(seq) + ","
           "\"temp1\":29,"
           "\"hum1\":65"
           "\"rssi\":-45"
           "}";
}


// ==========================
//  MQTT GÖNDERME FONKSİYONU
// ==========================
void SendTelemetry(mosquitto* mosq, const std::string& deviceId, const std::string& json)
{
    std::string topic = "devices/" + deviceId + "/telemetry";

    int rc = mosquitto_publish(
        mosq, nullptr,
        topic.c_str(),
        json.size(),
        json.c_str(),
        1, false
    );

    if (rc == MOSQ_ERR_SUCCESS)
        std::cout << "✓ Gönderildi -> " << deviceId << std::endl;
    else
        std::cout << "❌ Hata: " << mosquitto_strerror(rc) << std::endl;
}


// ==========================
//  MAIN
// ==========================
int main()
{
    mosquitto_lib_init();

    mosquitto* mosq = mosquitto_new("KUMES_MULTI_TEST_CLIENT", true, nullptr);
    if (!mosq)
    {
        std::cout << "Mosquitto client oluşturulamadı!" << std::endl;
        return 1;
    }

    std::string broker = "192.168.1.105";
    int port = 1883;

    std::cout << "Broker'a bağlanıyor..." << std::endl;
    int rc = mosquitto_connect(mosq, broker.c_str(), port, 60);

    if (rc != MOSQ_ERR_SUCCESS)
    {
        std::cout << "Bağlantı hatası: " << mosquitto_strerror(rc) << std::endl;
        return 1;
    }

    std::cout << "✓ Bağlantı başarılı!" << std::endl;

    int seqMehmet = 1;
    int seqFettah = 1;
    int seqYel = 1;

    std::cout << "=== 3 KÜMES GÖNDERİM DÖNGÜSÜ BAŞLADI ===" << std::endl;

    while (true)
    {
        // Mehmet Kümes
        SendTelemetry(mosq, "Mehmet_Kumes", MehmetJson(seqMehmet++));
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        // Fettah Kümes
        SendTelemetry(mosq, "Fettah_Kumes", FettahJson(seqFettah++));
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        // Yel Kümes
        SendTelemetry(mosq, "Yel_Kumes", YelJson(seqYel++));
        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        std::cout << "--- 3 Kümes birden gönderildi. 2 saniye bekleniyor... ---" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(10));
    }

    mosquitto_destroy(mosq);
    mosquitto_lib_cleanup();
    return 0;
}
