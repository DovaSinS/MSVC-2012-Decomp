#!/bin/sh
# Wine (WineHQ stable, with 32-bit support), msitools and a virtual display on a GitHub runner (Ubuntu 24.04).
set -eu
sudo dpkg --add-architecture i386
sudo mkdir -pm755 /etc/apt/keyrings
sudo wget -qO /etc/apt/keyrings/winehq-archive.key https://dl.winehq.org/wine-builds/winehq.key
sudo wget -qNP /etc/apt/sources.list.d/ https://dl.winehq.org/wine-builds/ubuntu/dists/noble/winehq-noble.sources
for try in 1 2 3; do sudo apt-get update -qq && break; sleep 10; done
sudo NEEDRESTART_SUSPEND=1 DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --no-install-recommends \
  winehq-stable msitools xvfb >/dev/null
wine --version
