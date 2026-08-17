#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

auto& wifi = WiFi;

const char* AP_SSID = "ESP32-Carro";
const char* AP_PASSWORD = "test1234";

WebServer server(80);
DNSServer dnsServer;

const byte DNS_PORT = 53;


// ========================================
// TB6612FNG PINS
// ========================================

// Motor A
const int PWMA = 32;
const int AIN1 = 33;
const int AIN2 = 26;

// Motor B
const int PWMB = 25;
const int BIN1 = 14;
const int BIN2 = 27;


// Motor speed
// 0   = stopped
// 255 = maximum
const int MOTOR_SPEED = 255;


// ========================================
// WEBPAGE
// ========================================

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>

<head>

<meta name="viewport"
      content="width=device-width, initial-scale=1, maximum-scale=1, user-scalable=no">

<title>RC Car Controller</title>

<style>

* {
    box-sizing: border-box;

    -webkit-user-select: none;
    user-select: none;

    -webkit-tap-highlight-color: transparent;
}

html, body {

    margin: 0;
    padding: 0;

    width: 100%;
    height: 100%;

    overflow: hidden;

    font-family: Arial, sans-serif;

    background: #181818;
    color: white;

    touch-action: manipulation;
}


.controller {

    width: 100%;
    height: 100%;

    display: flex;

    flex-direction: column;

    justify-content: space-around;

    align-items: center;

    padding: 20px;
}


h1 {

    margin: 0;

    font-size: 28px;

    color: #00aaff;
}


.status {

    font-size: 16px;

    color: #aaa;
}


.controls {

    width: 100%;

    max-width: 600px;

    display: flex;

    justify-content: space-between;

    align-items: center;

    gap: 30px;
}


.side {

    display: flex;

    flex-direction: column;

    align-items: center;

    gap: 12px;
}


.side-title {

    font-size: 16px;

    color: #888;

    margin-bottom: 5px;
}


button {

    width: 110px;
    height: 70px;

    font-size: 28px;

    font-weight: bold;

    border: none;

    border-radius: 15px;

    background: #292929;

    color: white;

    box-shadow: 0 5px 0 #111;

    touch-action: none;
}


button:active {

    background: #007bff;

    transform: translateY(4px);

    box-shadow: 0 1px 0 #111;
}


.stop {

    background: #c62828;

    width: 100px;
    height: 100px;

    border-radius: 50%;

    font-size: 20px;
}


.stop:active {

    background: #ff3333;
}


/* LANDSCAPE */

@media (orientation: landscape) {

    .controller {

        padding: 10px 30px;
    }

    h1 {

        font-size: 22px;
    }

    .status {

        font-size: 14px;
    }

    .controls {

        max-width: 850px;

        height: 75%;
    }

    .side {

        gap: 8px;
    }

    button {

        width: 120px;

        height: 65px;
    }

    .stop {

        width: 85px;

        height: 85px;
    }

}


/* PORTRAIT */

@media (orientation: portrait) {

    .controls {

        flex-direction: row;
    }

}

</style>

</head>


<body>


<div class="controller">


<h1>esp32 coso carro</h1>


<div class="status">

Status:

<span id="status">
Stopped
</span>

</div>


<div class="controls">


<!-- DRIVE -->

<div class="side">

<div class="side-title">
DRIVE
</div>


<button

onpointerdown="startCommand('forward')"

onpointerup="stopCommand()"

onpointercancel="stopCommand()">

▲

</button>


<button

class="stop"

onclick="sendCommand('stop')">

STOP

</button>


<button

onpointerdown="startCommand('backward')"

onpointerup="stopCommand()"

onpointercancel="stopCommand()">

▼

</button>

</div>



<!-- STEERING -->

<div class="side">

<div class="side-title">
STEERING
</div>


<button

onpointerdown="startCommand('left')"

onpointerup="stopCommand()"

onpointercancel="stopCommand()">

◀

</button>


<button

onpointerdown="startCommand('right')"

onpointerup="stopCommand()"

onpointercancel="stopCommand()">

▶

</button>

</div>


</div>


</div>



<script>


let commandTimer = null;


/* Send command */

function sendCommand(command) {

    fetch("/button?cmd=" + command)

    .then(response => response.text())

    .then(data => {

        document.getElementById("status").innerText = data;

    })

    .catch(error => {

        document.getElementById("status").innerText =
            "Connection Error";

    });

}



/* Start command */

function startCommand(command) {

    if (commandTimer !== null) {

        clearInterval(commandTimer);

    }


    sendCommand(command);


    commandTimer = setInterval(function() {

        sendCommand(command);

    }, 200);

}



/* Stop command */

function stopCommand() {

    if (commandTimer !== null) {

        clearInterval(commandTimer);

        commandTimer = null;

    }


    sendCommand("stop");

}



/* Prevent scrolling */

document.addEventListener(

    "touchmove",

    function(event) {

        event.preventDefault();

    },

    { passive: false }

);

</script>


</body>

</html>

)rawliteral";



// ========================================
// MOTOR A
// ========================================

void motorAForward() {

    digitalWrite(AIN1, HIGH);

    digitalWrite(AIN2, LOW);

    analogWrite(PWMA, MOTOR_SPEED);
}


void motorABackward() {

    digitalWrite(AIN1, LOW);

    digitalWrite(AIN2, HIGH);

    analogWrite(PWMA, MOTOR_SPEED);
}


void motorAStop() {

    analogWrite(PWMA, 0);

    digitalWrite(AIN1, LOW);

    digitalWrite(AIN2, LOW);
}



// ========================================
// MOTOR B
// ========================================

void motorBForward() {

    digitalWrite(BIN1, HIGH);

    digitalWrite(BIN2, LOW);

    analogWrite(PWMB, MOTOR_SPEED);
}


void motorBBackward() {

    digitalWrite(BIN1, LOW);

    digitalWrite(BIN2, HIGH);

    analogWrite(PWMB, MOTOR_SPEED);
}


void motorBStop() {

    analogWrite(PWMB, 0);

    digitalWrite(BIN1, LOW);

    digitalWrite(BIN2, LOW);
}



// ========================================
// BOTH MOTORS
// ========================================

void motorStop() {

    motorAStop();

    motorBStop();
}


void motorForward() {

    motorAForward();

    motorBForward();
}


void motorBackward() {

    motorABackward();

    motorBBackward();
}


// ========================================
// TURNING
// ========================================

void motorLeft() {

    // Motor A backward
    motorABackward();

    // Motor B forward
    motorBForward();
}


void motorRight() {

    // Motor A forward
    motorAForward();

    // Motor B backward
    motorBBackward();
}



// ========================================
// WEB SERVER
// ========================================

void handleRoot() {

    server.send(

        200,

        "text/html",

        webpage

    );

}



void handleButton() {

    if (!server.hasArg("cmd")) {

        server.send(

            400,

            "text/plain",

            "Missing command"

        );

        return;
    }


    String cmd = server.arg("cmd");


    Serial.print("Command: ");

    Serial.println(cmd);



    if (cmd == "forward") {

        Serial.println("FORWARD");

        motorForward();

    }


    else if (cmd == "backward") {

        Serial.println("BACKWARD");

        motorBackward();

    }


    else if (cmd == "left") {

        Serial.println("LEFT");

        motorLeft();

    }


    else if (cmd == "right") {

        Serial.println("RIGHT");

        motorRight();

    }


    else if (cmd == "stop") {

        Serial.println("STOP");

        motorStop();

    }


    else {

        server.send(

            400,

            "text/plain",

            "Unknown command"

        );

        return;
    }


    server.send(

        200,

        "text/plain",

        cmd

    );

}



// ========================================
// NOT FOUND
// ========================================

void handleNotFound() {

    server.sendHeader(

        "Location",

        "http://192.168.4.1/",

        true

    );


    server.send(

        302,

        "text/plain",

        ""

    );

}



// ========================================
// SETUP
// ========================================

void setup() {

    Serial.begin(115200);


    // Motor A pins

    pinMode(PWMA, OUTPUT);

    pinMode(AIN1, OUTPUT);

    pinMode(AIN2, OUTPUT);


    // Motor B pins

    pinMode(PWMB, OUTPUT);

    pinMode(BIN1, OUTPUT);

    pinMode(BIN2, OUTPUT);


    // Start stopped

    motorStop();



    // WiFi Access Point

    wifi.mode(WIFI_AP);


    wifi.softAP(

        AP_SSID,

        AP_PASSWORD

    );


    Serial.println();

    Serial.println(

        "ESP32 Access Point Init"

    );


    Serial.print("SSID: ");

    Serial.println(AP_SSID);


    Serial.print("Password: ");

    Serial.println(AP_PASSWORD);


    Serial.print("IP address: ");

    Serial.println(

        wifi.softAPIP()

    );



    // DNS

    dnsServer.start(

        DNS_PORT,

        "*",

        wifi.softAPIP()

    );



    // Web server

    server.on(

        "/",

        HTTP_GET,

        handleRoot

    );


    server.on(

        "/button",

        HTTP_GET,

        handleButton

    );


    server.onNotFound(

        handleNotFound

    );


    server.begin();


    Serial.println(

        "Web server started"

    );

}



// ========================================
// LOOP
// ========================================

void loop() {

    dnsServer.processNextRequest();

    server.handleClient();

}