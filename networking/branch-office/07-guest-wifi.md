# 7. Guest Wi-Fi

Add secure wireless access, then fix a connection fault and a security fault.

Time: 50 minutes

You need:

- Branch.pkt from lab 6

- Your tutor, who will add two faults

## Scenario

Visitors need Wi-Fi. A week after you install it, one laptop cannot connect. Staff have also seen a second network with almost the same name.

## Step-by-Step Instructions

### 1. Add the wireless network

1.  Add an access point (AccessPoint-PT). Connect Port 0 to SW1 FastEthernet0/11 with a copper straight-through cable.

2.  Open the access point → Config → Port 1. Use these settings.

| **Setting**     | **Value**                                      |
|-----------------|------------------------------------------------|
| SSID            | Branch-Guest                                   |
| Channel         | 6                                              |
| Authentication  | WPA2-PSK                                       |
| Pass phrase     | Choose a practice key of 12 or more characters |
| Encryption type | AES                                            |

3.  Add two laptops (LAPTOP1 and LAPTOP2). On each Physical tab, turn off the power, remove the network card and fit the WPC300N wireless card. Turn the power on.

4.  On each laptop, open Desktop → PC Wireless → Connect. Select Branch-Guest and enter the key.

5.  Set the laptops to DHCP, then test from LAPTOP1. Save Branch.pkt.

```text
ipconfig
ping 192.168.30.1
```

**Evidence**

*Screenshot 1 – The access point settings, with the key hidden*

*Screenshot 2 – LAPTOP1 connected, with an address that starts with 192.168.30*

### 2. Fix the wireless fault

1.  Give your file to your tutor, who will add one connection fault and one security fault. Do not watch.

2.  First, find out why a laptop cannot connect.

| **Connection fault**                                    | **My notes** |
|---------------------------------------------------------|--------------|
| Symptom                                                 |              |
| Checks: signal, SSID, security type, key and IP address |              |
| Cause                                                   |              |
| Fix                                                     |              |
| Proof that it works                                     |              |

**Evidence**

*Screenshot 3 – The connection fault before and after the fix*

### 3. Fix the wireless security fault

1.  Compare each access point with your settings in step 1. Check every access point on the network, where it is connected and what security it uses. These commands on SW1 will help.

```text
show mac address-table
show interfaces status
```

2.  Make the network safe. If a device should not be there, turn off its switch port. Change the port number if yours is different.

```text
enable
configure terminal
interface fastEthernet 0/5
shutdown
end
```

3.  Record what you found.

| **Security fault**               | **My notes** |
|----------------------------------|--------------|
| What is wrong and how I found it |              |
| What an attacker could do        |              |
| Action I took                    |              |
| Proof that the network is safe   |              |
| How to stop it happening again   |              |

**Questions**

Question 3.1: How would weak encryption, a deauthentication attack and repeated failed logins each look to a technician?

Answer:

**Evidence**

*Screenshot 4 – The security fault that you found*

*Screenshot 5 – The network after your fix*

### 4. Describe wireless networking

Answer in full sentences.

**Questions**

Question 4.1: Describe how a wireless network works. Include the access point, the SSID and the 802.11 standards.

Answer:

Question 4.2: Describe the differences between the 2.4 GHz, 5 GHz and 6 GHz bands.

Answer:

Question 4.3: Describe what channels are and why access points near each other should use different ones.

Answer:

Question 4.4: Describe what affects wireless coverage in a building.

Answer:

### 5. Describe wireless security

1.  Describe each type of security.

| **Security type**              | **Description** | **Should it be used today?** |
|--------------------------------|-----------------|------------------------------|
| Open network                   |                 |                              |
| WEP                            |                 |                              |
| WPA                            |                 |                              |
| WPA2 (Personal and Enterprise) |                 |                              |
| WPA3                           |                 |                              |

**Questions**

Question 5.1: Describe how keys, SSIDs and MAC address filters are used. Why are hidden SSIDs and MAC filters not enough by themselves?

Answer:

**Evidence**

*Screenshot 6 – Completed wireless security table*

## Check Your Work

- Both laptops are connected to Branch-Guest with WPA2.

- No unknown access point is active on the network.

- Branch.pkt is saved.

If a check fails, go back to that step before you continue. This is the last lab in the series.

## Evidence Checklist

| **Evidence**                                                       | **Done** | **Notes** |
|--------------------------------------------------------------------|----------|-----------|
| 1. The access point settings, with the key hidden                 | ☐        |           |
| 2. LAPTOP1 connected, with an address that starts with 192.168.30 | ☐        |           |
| 3. The connection fault before and after the fix                  | ☐        |           |
| 4. The security fault that you found                              | ☐        |           |
| 5. The network after your fix                                     | ☐        |           |
| 6. Completed wireless security table                              | ☐        |           |
| All questions and tables completed                                 | ☐        |           |
