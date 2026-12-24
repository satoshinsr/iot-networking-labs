# 4. Switches, routers and VLANs

Separate the office into VLANs and connect it to head office.

Time: 55 minutes

You need:

- Branch.pkt from lab 3

## Scenario

Your plan has separate networks for the office, servers and guests. You will now create them and add the link to head office.

## Step-by-Step Instructions

### 1. Create the VLANs

1.  On SW1, create the VLANs and choose their ports.

```text
enable
configure terminal
hostname SW1
vlan 10
name OFFICE
vlan 20
name SERVERS
vlan 30
name GUESTS
interface range fastEthernet 0/1 - 10
switchport mode access
switchport access vlan 10
interface range fastEthernet 0/11 - 12
switchport mode access
switchport access vlan 30
interface fastEthernet 0/24
switchport mode access
switchport access vlan 20
interface gigabitEthernet 0/1
switchport mode trunk
end
copy running-config startup-config
show vlan brief
show interfaces trunk
```

**Evidence**

*Screenshot 1 – show vlan brief and show interfaces trunk*

### 2. Route between the VLANs

1.  On R1, remove the old address and create one sub-interface for each VLAN.

```text
enable
configure terminal
interface gigabitEthernet 0/0
no ip address
no ipv6 address
interface gigabitEthernet 0/0.10
encapsulation dot1Q 10
ip address 192.168.10.1 255.255.255.0
ipv6 address 2001:db8:10::1/64
interface gigabitEthernet 0/0.20
encapsulation dot1Q 20
ip address 192.168.20.1 255.255.255.0
interface gigabitEthernet 0/0.30
encapsulation dot1Q 30
ip address 192.168.30.1 255.255.255.0
end
```

2.  Change SERVER1 to 192.168.20.20, mask 255.255.255.0 and gateway 192.168.20.1.

3.  From PC1, test the route to the server.

```text
ping 192.168.20.20
tracert 192.168.20.20
```

**Evidence**

*Screenshot 2 – PC1 reaching SERVER1 in another VLAN*

### 3. Connect to head office

1.  Add a second 2911 router (HQ) and a PC (HQ-PC). Use a copper crossover cable from R1 GigabitEthernet0/1 to HQ GigabitEthernet0/1. Use another crossover cable from HQ GigabitEthernet0/0 to HQ-PC.

2.  Set HQ-PC to 172.16.0.11, mask 255.255.255.0 and gateway 172.16.0.1.

3.  Enter these commands on HQ.

```text
enable
configure terminal
hostname HQ
interface gigabitEthernet 0/0
ip address 172.16.0.1 255.255.255.0
no shutdown
interface gigabitEthernet 0/1
ip address 10.0.0.2 255.255.255.252
no shutdown
exit
ip route 0.0.0.0 0.0.0.0 10.0.0.1
end
copy running-config startup-config
```

4.  Enter these commands on R1.

```text
configure terminal
interface gigabitEthernet 0/1
ip address 10.0.0.1 255.255.255.252
no shutdown
exit
ip route 172.16.0.0 255.255.255.0 10.0.0.2
end
copy running-config startup-config
show ip route
```

5.  From PC1, ping HQ-PC at 172.16.0.11. Save Branch.pkt.

**Questions**

Question 3.1: In show ip route, what do the letters C and S mean? Which router uses a default route, and why?

Answer:

**Evidence**

*Screenshot 3 – show ip route on R1*

*Screenshot 4 – PC1 reaching HQ-PC*

### 4. Describe how switches and routers work

1.  On SW1, look at the MAC address table and spanning tree.

```text
show mac address-table
show spanning-tree vlan 10
```

Answer in full sentences. Use your results as examples.

**Questions**

Question 4.1: Describe how SW1 learns MAC addresses and decides where to send a frame.

Answer:

Question 4.2: Describe the difference between a hub, an unmanaged switch and a managed switch.

Answer:

Question 4.3: Describe the purpose of uplink ports, and the difference between a Layer 2 and a Layer 3 switch.

Answer:

Question 4.4: Describe how R1 uses its routing table to send a packet from PC1 to HQ-PC.

Answer:

Question 4.5: Describe the difference between static routing, dynamic routing and a default route.

Answer:

Question 4.6: Describe how a router uses NAT, and the difference between a hardware router and software routing on a server.

Answer:

**Evidence**

*Screenshot 5 – The MAC address table and spanning tree output*

### 5. Explain the properties of routing and switching

1.  Explain how each property works and how it helps the branch office.

| **Property**                 | **Layer 2 or 3?** | **Explanation** | **Benefit for the branch office** |
|------------------------------|-------------------|-----------------|-----------------------------------|
| VLANs                        |                   |                 |                                   |
| Trunking                     |                   |                 |                                   |
| Spanning Tree Protocol (STP) |                   |                 |                                   |
| Static routing               |                   |                 |                                   |
| Dynamic routing              |                   |                 |                                   |

**Evidence**

*Screenshot 6 – Completed properties table*

### 6. Describe networking essentials

1.  Describe each element. Say where it is, or could be, used in your network.

| **Element** | **Description** | **Where it is or could be used** |
|-------------|-----------------|----------------------------------|
| TCP/IP      |                 |                                  |
| Ethernet    |                 |                                  |
| Subnetting  |                 |                                  |
| VLAN        |                 |                                  |
| VPN         |                 |                                  |
| DMZ         |                 |                                  |
| NIC teaming |                 |                                  |

**Evidence**

*Screenshot 7 – Completed networking essentials table*

## Check Your Work

- PC1 can reach SERVER1 and HQ-PC.

- show vlan brief lists OFFICE, SERVERS and GUESTS.

- Branch.pkt is saved.

If a check fails, go back to that step before you continue. Keep your files: the next lab starts from here.

## Evidence Checklist

| **Evidence**                                       | **Done** | **Notes** |
|----------------------------------------------------|----------|-----------|
| 1. show vlan brief and show interfaces trunk      | ☐        |           |
| 2. PC1 reaching SERVER1 in another VLAN           | ☐        |           |
| 3. show ip route on R1                            | ☐        |           |
| 4. PC1 reaching HQ-PC                             | ☐        |           |
| 5. The MAC address table and spanning tree output | ☐        |           |
| 6. Completed properties table                     | ☐        |           |
| 7. Completed networking essentials table          | ☐        |           |
| All questions and tables completed                 | ☐        |           |
