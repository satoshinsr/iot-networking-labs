# 2. Cables and connections

Build the first part of the network and find two connection faults.

Time: 50 minutes

You need:

- Cisco Packet Tracer

- Your plan from lab 1

- Your tutor, who will add two faults

## Scenario

The office furniture has arrived, so you can start building. Two staff computers will not connect, and you need to find out why.

## Step-by-Step Instructions

### 1. Build the office network

1.  In Packet Tracer, add a 2911 router (R1), a 2960 switch (SW1), two PCs (PC1 and PC2) and a server (SERVER1).

2.  Connect every cable with a copper straight-through cable.

| **From**              | **To**                 |
|-----------------------|------------------------|
| R1 GigabitEthernet0/0 | SW1 GigabitEthernet0/1 |
| PC1 FastEthernet0     | SW1 FastEthernet0/1    |
| PC2 FastEthernet0     | SW1 FastEthernet0/2    |
| SERVER1 FastEthernet0 | SW1 FastEthernet0/24   |

3.  On R1, open the CLI tab and enter these commands. Answer no if you are asked about the initial configuration. The loopback address acts like a website for your tests.

```text
enable
configure terminal
hostname R1
interface gigabitEthernet 0/0
ip address 192.168.10.1 255.255.255.0
no shutdown
interface loopback 0
ip address 10.99.99.1 255.255.255.255
end
copy running-config startup-config
```

4.  Set the IP addresses on the Desktop tab. Use the mask 255.255.255.0 and the gateway 192.168.10.1 for all three.

| **Device** | **IP address** |
|------------|----------------|
| PC1        | 192.168.10.11  |
| PC2        | 192.168.10.12  |
| SERVER1    | 192.168.10.20  |

5.  From each PC, test the network. Then save the file as Branch.pkt.

```text
ping 192.168.10.20
ping 10.99.99.1
```

**Evidence**

*Screenshot 1 – The finished topology with green link lights*

*Screenshot 2 – Successful pings from PC1 and PC2*

### 2. Find the connection faults

1.  Give your file to your tutor, who will add one hardware fault and one settings fault. Do not watch.

2.  Use the hardware checks first. In Packet Tracer, these take the place of a cable tester and a loopback plug.

| **Hardware check**  | **How to do it**                                                    | **What I found** |
|---------------------|---------------------------------------------------------------------|------------------|
| Link lights         | Look at both ends of every cable                                    |                  |
| Port and cable type | Hold the mouse over each cable and device                           |                  |
| Swap test           | Replace the suspect cable with a known good one in the correct port |                  |

3.  Then use the software tools on both PCs.

```text
ipconfig /all
ping 192.168.10.1
ping 10.99.99.1
tracert 10.99.99.1
```

4.  Record and fix both faults. Change only one thing at a time.

| **Fault record**       | **Fault 1 (hardware)** | **Fault 2 (settings)** |
|------------------------|------------------------|------------------------|
| Symptom                |                        |                        |
| Tools used and results |                        |                        |
| Cause                  |                        |                        |
| Fix                    |                        |                        |
| Proof that it works    |                        |                        |

**Questions**

Question 2.1: When would a technician use a cable tester, a loopback plug and a toner probe on a real network?

Answer:

Question 2.2: Why is it sensible to check the cable before the settings?

Answer:

**Evidence**

*Screenshot 3 – The link lights before and after you fixed the hardware fault*

*Screenshot 4 – The software tool results before and after you fixed the settings fault*

*Screenshot 5 – Completed fault record*

### 3. Describe media types

1.  Describe each type and give its characteristics. Use a reliable website and write its name under the table.

| **Media type**    | **Description** | **Maximum segment length** | **Typical speed** | **Bandwidth and attenuation** |
|-------------------|-----------------|----------------------------|-------------------|-------------------------------|
| UTP Cat5e         |                 |                            |                   |                               |
| UTP Cat6          |                 |                            |                   |                               |
| STP               |                 |                            |                   |                               |
| Coaxial           |                 |                            |                   |                               |
| Multi-mode fibre  |                 |                            |                   |                               |
| Single-mode fibre |                 |                            |                   |                               |
| Wireless (Wi-Fi)  |                 |                            |                   |                               |

**Evidence**

*Screenshot 6 – Completed media table with your source*

### 4. Explain what affects media

1.  Explain how each factor affects the media and how to reduce the problem.

| **Factor**                             | **How it affects copper, fibre and wireless** | **How to reduce the problem** |
|----------------------------------------|-----------------------------------------------|-------------------------------|
| Electromagnetic interference (EMI)     |                                               |                               |
| Crosstalk                              |                                               |                               |
| Electricity and lightning              |                                               |                               |
| Heat, water and building materials     |                                               |                               |
| Interception (listening to the signal) |                                               |                               |

**Questions**

Question 4.1: The link to the server room passes a lift motor. Which media would you choose? Explain why.

Answer:

**Evidence**

*Screenshot 7 – Completed factors table*

## Check Your Work

- Both PCs can ping SERVER1 and 10.99.99.1.

- Your fault record includes at least one hardware check and two software tools.

- Branch.pkt is saved.

If a check fails, go back to that step before you continue. Keep your files: the next lab starts from here.

## Evidence Checklist

| **Evidence**                                                                | **Done** | **Notes** |
|-----------------------------------------------------------------------------|----------|-----------|
| 1. The finished topology with green link lights                            | ☐        |           |
| 2. Successful pings from PC1 and PC2                                       | ☐        |           |
| 3. The link lights before and after you fixed the hardware fault           | ☐        |           |
| 4. The software tool results before and after you fixed the settings fault | ☐        |           |
| 5. Completed fault record                                                  | ☐        |           |
| 6. Completed media table with your source                                  | ☐        |           |
| 7. Completed factors table                                                 | ☐        |           |
| All questions and tables completed                                          | ☐        |           |
