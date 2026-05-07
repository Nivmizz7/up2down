{ stdenv, lib }:

stdenv.mkDerivation {
  pname = "up2down";
  version = "1.0.0";

  src = ../.;

  buildPhase = ''
    make CC=gcc
  '';

  installPhase = ''
    mkdir -p $out/bin
    install -D -m 0755 bin/up2down $out/bin/up2down
    install -D -m 0755 bin/down2up $out/bin/down2up
  '';

  meta = with lib; {
    description = "Simple character case transformation tools for Linux";
    longDescription = ''
      up2down and down2up are minimal C17 utilities for transforming file
      content. up2down converts text to UPPERCASE, down2up converts to lowercase.
      Pure POSIX/libc implementation with no external dependencies.
    '';
    homepage = "https://github.com/yourusername/up2down";
    license = licenses.mit;
    platforms = platforms.linux;
    maintainers = [ ];
  };
}
