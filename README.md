# NFC Security Demo (Research / Educational)

> **Purpose:** small demo for studying NFC authentication behaviors and demonstrating why NFC security can be weak.  
> **Author:** totoluto  
> **Date:** 2025-10-27  
> **Version:** 1.0

## ⚠️ Disclaimer & Ethics

This repository is provided **for research, defensive, and educational purposes only**. Do **not** use this code to access, clone, or tamper with NFC cards or systems that you do not own or do not have explicit permission to test. Unauthorized access to NFC-enabled devices or systems may be illegal and unethical.

If you are performing security research, obtain written permission from the owner and follow responsible disclosure practices.


## Overview

This project contains a compact Arduino/ESP sketch that demonstrates how an NFC reader interacts with tags and how authentication checks may succeed or fail. The code logs UID information and a basic authentication check to serial output for inspection and analysis.

## Circuit

![circuit_image.png](./screenshots/circuit_image.png)

## Software

The software which can be used to test this can be found in [this repository.](https://github.com/totoluto/nfc-attack-demo-software)

