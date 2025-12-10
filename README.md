[README.md](https://github.com/user-attachments/files/24075083/README.md)
# ESP32 SMS Sender using SMS Movers API

This project demonstrates how to send SMS messages from an ESP32 through
a simple web interface, using the SMS Movers API. The ESP32 hosts a
lightweight webserver with a button that triggers an SMS message to a
predefined phone number.

------------------------------------------------------------------------

## Features

-   Connects ESP32 to Wi-Fi.
-   Hosts a web page accessible on the local network.
-   Button on the web page sends an SMS through SMS Movers API.
-   Uses `HTTPClient` and `WiFiClientSecure` for secure HTTPS requests.
-   URL encoding ensures message compatibility.

------------------------------------------------------------------------

## Requirements

-   ESP32 development board
-   Arduino IDE with ESP32 board support installed
-   Wi-Fi access
-   Valid SMS Movers API key
-   Registered Sender ID with SMS Movers

------------------------------------------------------------------------

## Setup Instructions

### 1. Install ESP32 Board Package

In Arduino IDE: 1. Open **File \> Preferences** 2. Add this URL to
*Additional Boards Manager URLs*:
`https://dl.espressif.com/dl/package_esp32_index.json` 3. Go to **Tools
\> Board \> Boards Manager** 4. Search for *ESP32* and install.

------------------------------------------------------------------------

### 2. Install Required Libraries

All required libraries come pre-installed with ESP32: - `WiFi.h` -
`HTTPClient.h` - `WiFiClientSecure.h` - `WebServer.h`

------------------------------------------------------------------------

## Configuration

Open the code and update these lines:

    const char* smApiKey   = "YOUR_SMSMOVERS_API_KEY";
    const char* smSenderID = "SMSMOVER";
    const char* smPhone    = "+2547XXXXXXXX";

Replace them with your: - API key - Registered sender ID - Recipient
phone number

------------------------------------------------------------------------

## Usage

1.  Upload the code to your ESP32.

2.  Open Serial Monitor at **115200 baud**.

3.  Wait for the message showing:

        ESP32 IP: xxx.xxx.xxx.xxx

4.  Enter that IP in your browser.

5.  Click **Send Test SMS**.

6.  Check SMS inbox or logs on SMS Movers dashboard.

------------------------------------------------------------------------

## API Endpoint Used

The project uses the following SMS Movers API endpoint:

    POST https://smsmovers.com/api/sendsms

With parameters: - `api_key` - `sender_id` - `phone` - `message`

------------------------------------------------------------------------

## Notes

-   `client.setInsecure()` is used to bypass SSL certificate checks for
    testing.\
    For production, consider adding proper certificate verification.
-   Ensure your Sender ID is approved by SMS Movers.

------------------------------------------------------------------------

## License

This project is free for educational and research use.
