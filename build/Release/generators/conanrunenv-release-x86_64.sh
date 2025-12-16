script_folder="/home/stasik/ostis-example-app/build/Release/generators"
echo "echo Restoring environment" > "$script_folder/deactivate_conanrunenv-release-x86_64.sh"
for v in LD_LIBRARY_PATH DYLD_LIBRARY_PATH PATH
do
   is_defined="true"
   value=$(printenv $v) || is_defined="" || true
   if [ -n "$value" ] || [ -n "$is_defined" ]
   then
       echo export "$v='$value'" >> "$script_folder/deactivate_conanrunenv-release-x86_64.sh"
   else
       echo unset $v >> "$script_folder/deactivate_conanrunenv-release-x86_64.sh"
   fi
done

export LD_LIBRARY_PATH="/home/stasik/.conan2/p/scl-mb0c175e6a1b21/p/lib:/home/stasik/.conan2/p/ps-cobbe22066bd87d/p/lib:/home/stasik/.conan2/p/b/sc-ma06774013e2dfc/p/lib:$LD_LIBRARY_PATH"
export DYLD_LIBRARY_PATH="/home/stasik/.conan2/p/scl-mb0c175e6a1b21/p/lib:/home/stasik/.conan2/p/ps-cobbe22066bd87d/p/lib:/home/stasik/.conan2/p/b/sc-ma06774013e2dfc/p/lib:$DYLD_LIBRARY_PATH"
export PATH="/home/stasik/.conan2/p/b/sc-ma06774013e2dfc/p/bin:$PATH"