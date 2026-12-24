# 6. Follow the data

Trace a web page through the OSI layers and measure the network.

Time: 40 minutes

You need:

- Branch.pkt from lab 5

## Scenario

A trainee asks you, "What really happens when I open a web page?" You will follow the data and explain it.

## Step-by-Step Instructions

### 1. Trace a web request

1.  In Simulation mode, show only ARP, DNS, TCP and HTTP. On PC1, open http://www.branch.local and press Play.

2.  Select an HTTP message as it leaves PC1. Open the Outbound PDU Details tab.

3.  Complete the table.

| **Detail**                         | **Value** |
|------------------------------------|-----------|
| Source and destination MAC address |           |
| Source and destination IP address  |           |
| Source and destination port        |           |
| Application protocol               |           |

**Evidence**

*Screenshot 1 – The HTTP message with its layers*

*Screenshot 2 – The Outbound PDU Details tab*

### 2. Identify default ports

1.  In SERVER1 → Services, look at the services that a server can offer. Identify the default port for each protocol.

| **Service**          | **Default port** | **TCP, UDP or both** | **What it is used for** |
|----------------------|------------------|----------------------|-------------------------|
| HTTP                 |                  |                      |                         |
| HTTPS                |                  |                      |                         |
| DNS                  |                  |                      |                         |
| DHCP                 |                  |                      |                         |
| SSH                  |                  |                      |                         |
| Telnet               |                  |                      |                         |
| FTP                  |                  |                      |                         |
| SMTP                 |                  |                      |                         |
| Remote Desktop (RDP) |                  |                      |                         |
| NTP                  |                  |                      |                         |

2.  Highlight the ports that you saw in step 1.

**Questions**

Question 2.1: Why is it useful for a technician to know the default ports?

Answer:

**Evidence**

*Screenshot 3 – Completed ports table*

### 3. Describe the OSI model

1.  Describe what happens at each layer when PC1 opens the web page.

| **Layer**      | **What happens at this layer** | **Protocol or device in my example** |
|----------------|--------------------------------|--------------------------------------|
| 7 Application  |                                |                                      |
| 6 Presentation |                                |                                      |
| 5 Session      |                                |                                      |
| 4 Transport    |                                |                                      |
| 3 Network      |                                |                                      |
| 2 Data Link    |                                |                                      |
| 1 Physical     |                                |                                      |

**Questions**

Question 3.1: Describe how the OSI model guides people who design networks and make equipment.

Answer:

Question 3.2: Describe how the OSI model supports the relationship between protocols and services. Use HTTP, TCP and IP as your example.

Answer:

**Evidence**

*Screenshot 4 – Completed OSI table*

### 4. Measure network features

1.  Return to Realtime mode. On SW1, look at the port that PC1 uses. Find the bandwidth (BW), delay (DLY) and duplex.

```text
enable
show interfaces fastEthernet 0/1
```

2.  Make the port slower, then look again.

```text
configure terminal
interface fastEthernet 0/1
speed 10
end
show interfaces fastEthernet 0/1
```

3.  From the PC1 Command Prompt, run a test and write down the average time.

```text
ping 172.16.0.11
```

4.  On SW1, return the port to automatic speed.

```text
configure terminal
interface fastEthernet 0/1
speed auto
end
copy running-config startup-config
```

5.  Explain how each feature affects the people who use the network.

| **Feature**              | **Explanation** | **Effect on a video call** |
|--------------------------|-----------------|----------------------------|
| Bandwidth                |                 |                            |
| Throughput               |                 |                            |
| Latency                  |                 |                            |
| Jitter                   |                 |                            |
| Half and full duplex     |                 |                            |
| Quality of Service (QoS) |                 |                            |

**Questions**

Question 4.1: Explain why throughput is usually lower than bandwidth.

Answer:

**Evidence**

*Screenshot 5 – The port at normal speed and at 10 Mbps*

*Screenshot 6 – Completed network features table*

## Check Your Work

- The HTTP destination port in your trace matches your ports table.

- The port on SW1 uses automatic speed again.

If a check fails, go back to that step before you continue. Keep your files: the next lab starts from here.

## Evidence Checklist

| **Evidence**                                | **Done** | **Notes** |
|---------------------------------------------|----------|-----------|
| 1. The HTTP message with its layers        | ☐        |           |
| 2. The Outbound PDU Details tab            | ☐        |           |
| 3. Completed ports table                   | ☐        |           |
| 4. Completed OSI table                     | ☐        |           |
| 5. The port at normal speed and at 10 Mbps | ☐        |           |
| 6. Completed network features table        | ☐        |           |
| All questions and tables completed          | ☐        |           |
