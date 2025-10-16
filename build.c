#include "build.h"

#define TARGET "self-extractor"

#define MACOS_FLAGS ""

void build_lib(int debug){
    BuildCtx ctx = build_init();
    build_set_src_dir(&ctx, "src");
    build_set_build_dir(&ctx, "build");
    build_make_dir(ctx.build_dir);

    if (!debug){
        build_set_cflags(&ctx, "-Wall -O2");
        build_set_ldflags(&ctx, ""MACOS_FLAGS);
        build_add_entry_point(&ctx, "main.c",TARGET);
    }else{
        build_set_cflags(&ctx, "-Wall -Werror -g -fsanitize=address");
        build_set_ldflags(&ctx, "-fsanitize=address "MACOS_FLAGS);
        build_add_entry_point(&ctx, "main.c",TARGET"d");
    }

    build_compile(&ctx, "*.c");
    build_link_all(&ctx);
}

int main(int argc, char **argv) {

    if (build_has_arg(argc, argv, 1, "clean")){
        BUILD_RUN_CMD("rm", "-rf", "build");
    }

    build_lib(build_has_arg(argc, argv, 1, "debug"));

    if (build_has_arg(argc, argv, 1, "run")){
        if(build_has_arg(argc, argv, 1, "debug")){
            BUILD_RUN_CMD("zip", "build/build.zip", "build.c");
            BUILD_RUN_CMD("cat", "build/build.zip", ">>","./build/"TARGET"d");
            BUILD_RUN_CMD("./build/"TARGET"d","-list");
            BUILD_RUN_CMD("./build/"TARGET"d","-extract","build.c");
        }else{
            BUILD_RUN_CMD("zip", "build/build.zip", "build.c");
            BUILD_RUN_CMD("cat", "build/build.zip", ">>","./build/"TARGET);
            BUILD_RUN_CMD("./build/"TARGET,"-list");
            BUILD_RUN_CMD("./build/"TARGET,"-extract","build.c");
        }
    }

    return 0;
}
