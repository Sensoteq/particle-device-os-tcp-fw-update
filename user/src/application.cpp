/*
 * Copyright (c) 2019 Particle Industries, Inc.  All rights reserved.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation, either
 * version 3 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHAN'TABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, see <http://www.gnu.org/licenses/>.
 */

/* Includes ------------------------------------------------------------------*/
#include "application.h"

/* This function is called once at start up ----------------------------------*/
void setup()
{
    // Configure the on-board Blue LED
    pinMode(D7, OUTPUT);

    // Set a static IP for the module
    Ethernet.setConfig(NetworkInterfaceConfig()
    .source(NetworkInterfaceConfigSource::STATIC)
    .address({192,168,15,2}, {255,255,255,0}));
}

/* This function loops forever -----------------------------------------------*/
void loop()
{
    // Toggle the Blue LED on and off
    // NOTE: For blinky binaries to remain the same file size, the delay time should always take up the same number of bytes for each
    //       e.g. delay(100) = 1 bytes (<256)
    //       e.g. delay(256) = 2 bytes 
    //       e.g. delay(60000) = 2 bytes (<65536)
    digitalWrite(D7, HIGH); 
    delay(1024); 
    digitalWrite(D7, LOW); 
    delay(1024);
}
