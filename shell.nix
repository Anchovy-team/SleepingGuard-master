{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  nativeBuildInputs = [
    pkgs.cmake
    pkgs.pkg-config
    pkgs.qtcreator
    pkgs.gdb
    pkgs.openssl
    pkgs.grpc
    pkgs.protobuf
  ];

  buildInputs = [
    pkgs.stdenv.cc.cc
    pkgs.qt6.qtbase
    pkgs.qt6.qttools
    pkgs.qt6.qtsvg
    pkgs.qt6.qtbase.dev
    pkgs.qt6.wrapQtAppsHook
  ];
}

