{
  description = "NomOS official artwork";
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";
  outputs = { self, nixpkgs }:
    let
      catalogue = builtins.fromJSON (builtins.readFile ./artwork.json);
      systems = [ "x86_64-linux" "aarch64-linux" ];
    in {
      lib.artwork = catalogue;
      packages = nixpkgs.lib.genAttrs systems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          inherit (pkgs) lib;
          bundle = kind:
            let
              entries = builtins.filter (item: item.kind == kind) catalogue.artwork;
              previews = lib.optionalAttrs (kind == "atmosphere") catalogue.standardPreviews;
              index = catalogue // { artwork = entries; standardPreviews = previews; };
              files = entries ++ map (item: item.preview) (builtins.filter (i: i ? preview) entries)
                ++ builtins.attrValues previews;
              copy = file: ''
                install -Dm444 ${lib.escapeShellArg "${self}/${file.path}"} "$out"/${lib.escapeShellArg file.path}
              '';
            in pkgs.runCommand "nomos-artwork-${kind}-v1" { } ''
              mkdir -p "$out"
              cp ${pkgs.writeText "artwork.json" (builtins.toJSON index)} "$out/artwork.json"
              cp ${self}/LICENSE ${self}/PROVENANCE.md "$out/"
              ${lib.concatMapStrings copy files}
              cd "$out"
              sha256sum -c ${pkgs.writeText "checksums" (lib.concatMapStrings (f: "${f.sha256}  ${f.path}\n") files)}
            '';
        in {
          standard = bundle "standard";
          applications = bundle "applications";
          atmosphere = bundle "atmosphere";
          manifest = pkgs.writeText "nomos-artwork-v1.json" (builtins.toJSON catalogue);
        });
    };
}
