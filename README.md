<a href='https://build.galaxyproject.eu/job/usegalaxy-eu/job/VGCN-Infrastructure-Playbook/'><img src='https://build.galaxyproject.eu/buildStatus/icon?job=usegalaxy-eu%2FVGCN-Infrastructure-Playbook'></a>
# VGCN Infrastructure Playbook
## What this does
- Install and configure HTCondor, based on group based variables
- Add HTCondor Token for EU
- Install AutoFS and configure mountpoints
- Add a Telegraf `output.conf` with Galaxy Europe's Telegraf credentials
- Load BPF LSM mitigations for the Linux kernel "UAR" vulnerabilities (`usegalaxy_eu.cve` role, see usegalaxy-eu/issues#1143)
## Requirements
- Vault password
- Mountpoints variables from https://github.com/usegalaxy-eu/mounts
