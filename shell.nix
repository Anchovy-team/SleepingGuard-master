{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  nativeBuildInputs = [
    pkgs.cmake
    pkgs.pkg-config
    pkgs.qtcreator
    pkgs.gdb
  ];

  buildInputs = [
    pkgs.stdenv.cc.cc
    pkgs.qt6.qtbase
    pkgs.qt6.qttools
    pkgs.qt6.qtsvg   # optional
  ];
}

