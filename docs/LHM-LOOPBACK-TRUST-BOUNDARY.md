# LibreHardwareMonitor Endpoint Trust Boundary

VitaMon reads the LibreHardwareMonitor JSON tree from the PC itself. The endpoint validator now accepts only unauthenticated plain HTTP URLs whose host is `localhost` or a loopback IP address, with the exact `/data.json` path. Remote hosts, HTTPS, embedded credentials, query/fragment components and lookalike hostnames are rejected before any network request is made.

This is an SSRF boundary, not a transport-authentication mechanism. The local LHM service should remain bound to loopback and should not be exposed to untrusted networks.

Host tests prove that rejected URLs never reach `urlopen` and that IPv4/IPv6 loopback forms are accepted. They do not test Windows firewall behavior or PS Vita UDP reception.
