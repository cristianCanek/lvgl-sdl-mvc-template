# LVGL + SDL Model-View-Controller template

Model-View-Controller design pattern template for developing applications using LVGL + SDL.

Use this template and modify it as your convenience. This is the application's architecture for reference:

```mermaid
sequenceDiagram
    actor User
    User ->>+ View: Interacts
    View ->>+ Controller: Request process
    opt If needed
    Controller ->>+ Model: Ask to provide data
    Model->>- Controller: Return data
    end
    Controller ->>- View: Refreshes UI
    View ->>- User: Displays data
```


## Notes

- Default application executable file is named `mvc_template`, you can customize this name by replacing all the `mvc_template` strings from `CMakeLists.txt` config file for the name you want to use.
- If you plan to read external files, modify the `LV_FS_STDIO_PATH` variable value from `lv_conf.h` file to reflect the actual system directory where your application will be running from.
