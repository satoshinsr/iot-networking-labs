# 3. IPv4 and IPv6 addresses

Use both types of address on the same network and explain how they work.

Time: 45 minutes

You need:

- Branch.pkt from lab 2

## Scenario

Head office is starting to use IPv6. The branch must use IPv4 and IPv6 at the same time, which is called dual stack.

## Step-by-Step Instructions

### 1. Investigate IPv4

1.  On PC2, change the IP setting from Static to DHCP. There is no DHCP server yet, so wait for the request to fail.

2.  Open the Command Prompt on PC2 and write down the address.

```text
ipconfig
ping 192.168.10.1
```

3.  Set PC2 back to its static address 192.168.10.12. Test it again.

**Questions**

Question 1.1: What type of address did PC2 give itself? Why could it not reach the router?

Answer:

**Evidence**

*Screenshot 1 – The automatic address on PC2 and the failed ping*

### 2. Divide a network

1.  The office could divide 192.168.10.0/24 into four smaller networks. Complete the table. The first row is done for you.

| **Subnet** | **Network address** | **First usable address** | **Last usable address** | **Broadcast address** |
|------------|---------------------|--------------------------|-------------------------|-----------------------|
| 1          | 192.168.10.0/26     | 192.168.10.1             | 192.168.10.62           | 192.168.10.63         |
| 2          |                     |                          |                         |                       |
| 3          |                     |                          |                         |                       |
| 4          |                     |                          |                         |                       |

**Questions**

Question 2.1: How many devices can each /26 network have?

Answer:

**Evidence**

*Screenshot 2 – Completed subnet table*

### 3. Add IPv6

1.  On R1, turn on IPv6 and add an address.

```text
enable
configure terminal
ipv6 unicast-routing
interface gigabitEthernet 0/0
ipv6 address 2001:db8:10::1/64
ipv6 address fe80::1 link-local
end
copy running-config startup-config
```

2.  On PC1 and PC2, open IP Configuration and set IPv6 to Automatic. Then test from PC1.

```text
ipv6config
ping 2001:db8:10::1
```

3.  Ping the IPv6 address of PC2. Use the address shown on your PC2.

4.  Complete the table with the addresses from PC1.

| **Address on PC1**             | **Value** | **What it is used for** |
|--------------------------------|-----------|-------------------------|
| IPv4 address and mask          |           |                         |
| IPv4 gateway                   |           |                         |
| IPv6 global address and prefix |           |                         |
| IPv6 link-local address        |           |                         |
| IPv6 gateway                   |           |                         |

**Evidence**

*Screenshot 3 – ipv6config on PC1 and successful IPv6 pings*

*Screenshot 4 – Completed address table*

### 4. Explain the properties of IP addressing

1.  Explain each property and give an example address.

| **Property**         | **Explanation** | **Example** |
|----------------------|-----------------|-------------|
| Subnet mask and CIDR |                 |             |
| Public address       |                 |             |
| Private address      |                 |             |
| Unicast              |                 |             |
| Broadcast            |                 |             |
| Multicast            |                 |             |

**Questions**

Question 4.1: Explain why a company would divide its network into subnets.

Answer:

**Evidence**

*Screenshot 5 – Completed properties table*

### 5. Describe IPv4 and IPv6

Answer in full sentences.

**Questions**

Question 5.1: Describe the structure of an IPv4 address and the address ranges of Class A, Class B and Class C.

Answer:

Question 5.2: Describe static addressing, the default gateway and APIPA (169.254 addresses).

Answer:

Question 5.3: Describe how network address translation (NAT) lets many devices share one public address.

Answer:

Question 5.4: Describe the structure of an IPv6 address, including its length, prefix and how it can be shortened.

Answer:

Question 5.5: Describe three types of IPv6 address: global unicast, link-local and multicast.

Answer:

Question 5.6: Describe dual stack and tunnelling, and why companies use them.

Answer:

## Check Your Work

- Both PCs work with IPv4 and IPv6.

- PC2 has its static IPv4 address again.

- Your four subnets do not overlap.

If a check fails, go back to that step before you continue. Keep your files: the next lab starts from here.

## Evidence Checklist

| **Evidence**                                         | **Done** | **Notes** |
|------------------------------------------------------|----------|-----------|
| 1. The automatic address on PC2 and the failed ping | ☐        |           |
| 2. Completed subnet table                           | ☐        |           |
| 3. ipv6config on PC1 and successful IPv6 pings      | ☐        |           |
| 4. Completed address table                          | ☐        |           |
| 5. Completed properties table                       | ☐        |           |
| All questions and tables completed                   | ☐        |           |
