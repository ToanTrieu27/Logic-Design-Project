#include "DhtSensor.h"


DHT dht(DHT_PIN, DHT_TYPE);

void dht_init() {
    dht.begin();
}

bool dht_read(float *temperature, float *humidity) {
    if (temperature == nullptr || humidity == nullptr) return false;

    float h = dht.readHumidity();
    float t = dht.readTemperature(); 

    if (isnan(h) || isnan(t)) {
        return false;
    }

    *temperature = t;
    *humidity    = h;
    return true;
}
