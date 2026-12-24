# 5. Automatic addresses and names

Set up DHCP and DNS for the branch and follow a name lookup.

Time: 45 minutes

You need:

- Branch.pkt from lab 4

## Scenario

Staff should not have to type IP addresses. SERVER1 will give addresses to each network and turn names into addresses.

## Step-by-Step Instructions

### 1. Set up DHCP

1.  On SERVER1, open Services → DHCP. Turn the service On.

2.  Add two pools. Type the values and select Add for each one. Do not select Save, because that changes the default pool.

| **Setting**             | **Office pool** | **Guest pool** |
|-------------------------|-----------------|----------------|
| Pool name               | OFFICE          | GUESTS         |
| Default gateway         | 192.168.10.1    | 192.168.30.1   |
| DNS server              | 192.168.20.20   | 192.168.20.20  |
| Start IP address        | 192.168.10.100  | 192.168.30.100 |
| Subnet mask             | 255.255.255.0   | 255.255.255.0  |
| Maximum number of users | 50              | 20             |

3.  SERVER1 is in a different VLAN, so R1 must pass on the requests. This is called a DHCP relay.

```text
enable
configure terminal
interface gigabitEthernet 0/0.10
ip helper-address 192.168.20.20
interface gigabitEthernet 0/0.30
ip helper-address 192.168.20.20
end
copy running-config startup-config
```

4.  Change PC1 and PC2 to DHCP. Check the address on PC1.

```text
ipconfig /all
```

**Evidence**

*Screenshot 1 – Both DHCP pools on SERVER1*

*Screenshot 2 – PC1 with an address from the OFFICE pool*

### 2. Set up DNS

1.  On SERVER1, open Services → DNS. Turn the service On and add these records.

| **Name**              | **Type** | **Value**        |
|-----------------------|----------|------------------|
| www.branch.local      | A Record | 192.168.20.20    |
| intranet.branch.local | CNAME    | www.branch.local |

2.  Check that the HTTP service is On. Then test the names from PC1.

```text
nslookup www.branch.local
ping intranet.branch.local
```

3.  Open the Web Browser on PC1 and go to http://www.branch.local.

**Evidence**

*Screenshot 3 – The DNS records and the nslookup result*

*Screenshot 4 – The web page opened by name*

### 3. Follow a name lookup

1.  Select Simulation mode. In Edit Filters, show only DNS, DHCP and HTTP.

2.  Open http://www.branch.local again on PC1 and press Play. Select the first DNS message, then the DNS reply.

3.  Complete the table.

| **Message**  | **From IP address** | **To IP address** | **What it asks or answers** |
|--------------|---------------------|-------------------|-----------------------------|
| DNS query    |                     |                   |                             |
| DNS reply    |                     |                   |                             |
| HTTP request |                     |                   |                             |

**Questions**

Question 3.1: Describe the name resolution process step by step, from typing www.branch.local to opening the page. Include the local cache, the resolver and the DNS server.

Answer:

Question 3.2: Describe what happens if the DNS server does not know a name on the Internet. Include root, top-level domain and authoritative servers.

Answer:

**Evidence**

*Screenshot 5 – The DNS query and the DNS reply in Simulation mode*

### 4. Summarise DNS concepts

1.  Write a summary of DNS in 120 to 150 words. Include its purpose, DNS servers, A, AAAA, CNAME and MX records, and dynamic DNS.

**Evidence**

*Screenshot 6 – Your DNS summary*

### 5. Explain the properties of DHCP

1.  Explain each property. Use your own network for the examples.

| **Property**         | **Explanation** | **Example from this network** |
|----------------------|-----------------|-------------------------------|
| DORA (four messages) |                 |                               |
| Scope or pool        |                 |                               |
| Lease time           |                 |                               |
| Options              |                 |                               |
| Reservation          |                 |                               |
| Exclusion            |                 |                               |
| Relay agent          |                 |                               |

**Questions**

Question 5.1: Explain what would happen to PC1 if the DHCP server stopped and its lease ended.

Answer:

**Evidence**

*Screenshot 7 – Completed DHCP table*

## Check Your Work

- PC1 and PC2 have addresses that start with 192.168.10.1 and end in 100 or more.

- Both names work from PC1.

- Branch.pkt is saved.

If a check fails, go back to that step before you continue. Keep your files: the next lab starts from here.

## Evidence Checklist

| **Evidence**                                           | **Done** | **Notes** |
|--------------------------------------------------------|----------|-----------|
| 1. Both DHCP pools on SERVER1                         | ☐        |           |
| 2. PC1 with an address from the OFFICE pool           | ☐        |           |
| 3. The DNS records and the nslookup result            | ☐        |           |
| 4. The web page opened by name                        | ☐        |           |
| 5. The DNS query and the DNS reply in Simulation mode | ☐        |           |
| 6. Your DNS summary                                   | ☐        |           |
| 7. Completed DHCP table                               | ☐        |           |
| All questions and tables completed                     | ☐        |           |
