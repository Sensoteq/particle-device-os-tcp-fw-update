#include "spark_wiring.h"
#include "spark_wiring_tcpclient.h"
#include "spark_wiring_usbserial.h"
#include "spark_wiring_tcpserver.h"
#include "firmware_update.h"
#include "system_threading.h"

using namespace particle::system;

namespace {

// TCP server on port 8080 for firmware update
TCPServer updateServer(8080);
TCPClient client;

bool updateInProgress [[maybe_unused]] = false;


void handleClient(TCPClient& c) {

    // Expecting a binary of a fixed size in bytes
    size_t size = 4754;

    // Start the firmware update
    int r = FirmwareUpdate::instance()->startUpdate(size, nullptr, nullptr,
        (particle::FirmwareUpdateFlag)(particle::FirmwareUpdateFlag::NON_RESUMABLE));
    if (r != 0) {
        c.println("*** ERROR: Failed to start the firmware update ***");
        return;
    }

    size_t offset = 0;
    const size_t BUF_SIZE = 512;
    uint8_t buf[BUF_SIZE];
    c.printf("Reading incoming firmware binary..."); 
     
    while (offset < size) {
        int n = c.read(buf, min(BUF_SIZE, size - offset));
        if (n > 0) {
            int w = FirmwareUpdate::instance()->saveChunk((const char*)buf, n, offset, offset+n);
            if (w != 0) {
                c.printlnf("*** ERROR: Failure writing the firmware binary at byte offset %i ***", offset);
                return;
            }
            for (uint16_t i = offset; i < (offset+n); i++) {
            }
        }
        else if (n == 0) {
            // Peer closed before full file arrived
            c.printf("EOF at offset %d (expected %d)\n", offset, size);
            break;
        }
        else {
            c.printlnf("*** ERROR: Failed to read the firmware binary at offset %i ***", offset);
            if (!c.connected()) {
                Serial.println("Connection closed");
                break;
            }
        }
        // Serial.printlnf("Size: %u -- offset: %u -- n: %i -- offset+n: %i", size, offset, n, (offset+n));
        offset += n;
    }
    c.println("OK"); 
    c.printf("Updating..."); 

    // Finish the firmware update
    int finish = FirmwareUpdate::instance()->finishUpdate((particle::FirmwareUpdateFlag)0);
    if (finish == 0) {
        c.printlnf("OK");
        c.printlnf("Rebooting...");
    }
    else {
        c.printlnf("*** ERROR: Failed to finish the firmware update (%i) *** ", finish);
        return;
    }

    // Short delay to allow serial messages to go out before reboot
    delay(10);

    // Terminate the TCP connection
    c.stop();
    
    // Reboot the device into the new firmware
    System.reset();
}

} // namespace

// This gets called from the system loop
void system_update_tcp_loop() {
    TCPClient client = updateServer.available();
    if (client.connected()) {
        handleClient(client);
    }
}

// This gets called once at system init
void system_update_tcp_init() {
    Serial.println("Firmware Update Server Init!");
    updateServer.begin();
}
