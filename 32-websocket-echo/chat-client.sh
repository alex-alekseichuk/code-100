#!/usr/bin/env bash
name=${1:-`whoami`}
(printf '%s\n' $name; exec cat) | websocat ws://localhost:8080
