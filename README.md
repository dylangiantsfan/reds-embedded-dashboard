# Red's Embedded Dashboard

A customizable embedded vehicle performance dashboard written in C for Linux, utilizing OBD-II diagnostics.

## Overview

Red's Embedded Dashboard is a personal systems programming project focused on retrieving, interpreting, and displaying real-time vehicle performance diagnostic data.

Originally inspired by my 2025 CFMOTO 450CL-C motorcycle, the application aims to support multiple OBD-II-compatible vehicles without relying on a vehicle-specific implementation.

## Project Goals

- Communicate with an OBD-II adapter using native Linux serial interfaces.
- Retrieve and decode vehicle diagnostic data.
- Automatically discover supported diagnostic parameters.
- Implement continuous, reliable data acquisition.
- Develop a customizable graphical performance dashboard.
- Eventually deploy the application on an embedded Linux device.
- Look really good on my resume

## Development and Testing

**Development environment:**
- Ubuntu Linux
- C
- GCC and GNU Make
- VMware Workstation Pro

**Testing vehicles:**
- 2025 CFMOTO 450CL-C
- 2008 Honda Civic Si

**Diagnostic hardware:**
- ELM327-compatible USB OBD-II adapter

## Development Roadmap

- [ ] Phase 0 — Development environment setup
- [ ] Phase 1 — Hardware communication and feasibility
- [ ] Phase 2 — Basic OBD-II reader
- [ ] Phase 3 — Continuous data acquisition
- [ ] Phase 4 — Graphical dashboard
- [ ] Phase 5 — Embedded Linux deployment
- [ ] Phase 6 — Vehicle integration

## Motivation

This is purely a passion project, its an opportunity to expand my knowledge of C, programming in Linux, embedded systems, and hardware communication with an independent project that combines two things I love, programming and going fast.


## Project Status

Currently in early development. Hardware compatibility and supported diagnostic parameters have not yet been verified.