{
  description = "AngelicReverseDelay environment";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    # nixpkgs.url = "path:~/nixpkgs"; 
    flake-utils.url = "github:numtide/flake-utils";
    # nix-buildproxy.url = "github:polygon/nix-buildproxy"; # for using cmake fetch content for builds in mkDerivation, since internet access is blocked in nix builds
  };

  outputs = { self, nixpkgs, flake-utils, ... }:
    flake-utils.lib.eachDefaultSystem (system:
    
      let
        # nix-buildproxy.overlays.default

        overlays = [
          (final: prev: {

          })
        ];

        # pkgs = nixpkgs.legacyPackages.${system}; # convenience method when you're not applying overlays or custom configurations

        pkgs = import nixpkgs {
            inherit system;
            overlays = overlays;

        };

        nativeBuildInputs = with pkgs; [
          cmake
          pkg-config
        ];
        
        buildInputs = with pkgs; [
          clang
          # juce

          # dependencies of using juce with cmake
          libsysprof-capture
          pcre2
          util-linux # has mount
          libselinux
          libsepol
          libthai
          libxkbcommon
          libdatrie
          libdeflate
          lerc
          xz
          libwebp
          glib
          libepoxy
          sqlite # sqlite3

          # juce_audio_devices
          alsa-lib
          libjack2
 
          # juce_audio_processors
          ladspa-sdk
 
          # juce_core
          curl
 
          # juce_graphics
          fontconfig
          freetype  
 
          # juce_gui_basics
          xorg.libX11
          xorg.libXcomposite
          xorg.libXcursor
          xorg.libXext
          xorg.libXinerama
          xorg.libXrandr
          xorg.libXrender
          xorg.libXtst
          xorg.libXdmcp  
 
          # juce_gui_extra
          webkitgtk_4_1
          webkitgtk_4_1.dev  # libwebkit2gtk-4.1-dev (or 4.0 for older systems)
          gtk3
          gtk3.dev
 
          # juce_opengl
          libGLU
          mesa  
        ];
        
      in
      {
        # Development shell - reuse common dependencies and environment
        devShells.build= pkgs.mkShell {

          nativeBuildInputs = nativeBuildInputs;
          
          buildInputs = buildInputs;
          
          shellHook = ''
            # export JUCE_PATH=
          '';
        };

        devShells.default = self.devShells.${system}.build;
      });
}