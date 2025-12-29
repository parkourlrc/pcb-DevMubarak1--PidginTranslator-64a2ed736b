/*
 * PidginTranslator 3D Case Design
 * OpenSCAD parametric design for handheld translator device
 * 
 * Usage:
 * 1. Open in OpenSCAD
 * 2. Change 'part_to_render' variable to select which part to export
 * 3. Press F6 to render
 * 4. Export to STL (File > Export > Export as STL)
 * 
 * Author: PidginTranslator Project
 * License: MIT
 */

// =============================================
// CONFIGURATION - CHANGE THESE TO SELECT PART
// =============================================

// Which part to render? Options:
// "front_panel", "back_panel", "left_side", "right_side", 
// "battery_door", "power_button", "volume_button", "assembly"
part_to_render = "assembly";  // Change this to render different parts

// =============================================
// GLOBAL PARAMETERS
// =============================================

// Overall dimensions
case_length = 120;      // mm
case_width = 75;        // mm
case_height = 22;       // mm (total thickness)
wall_thickness = 2.5;   // mm
corner_radius = 3;      // mm

// Display cutout
display_width = 76;     // mm (3.5" LCD viewable area + bezel)
display_height = 52;    // mm
display_bezel = 2;      // mm around display
display_offset_y = 8;   // mm from top edge

// Component clearances
lcd_thickness = 3;      // mm
pcb_thickness = 1.6;    // mm
component_clearance = 2; // mm above components

// Screw posts
screw_post_diameter = 6;    // mm (outer diameter)
screw_hole_diameter = 3.2;  // mm (M3 screw)
screw_post_height = 18;     // mm

// Battery compartment
battery_length = 70;    // mm (18650 battery)
battery_diameter = 18.5; // mm
battery_clearance = 2;  // mm

// Buttons
power_button_diameter = 8;  // mm
volume_button_width = 6;    // mm
volume_button_height = 12;  // mm
button_spacing = 15;        // mm between volume buttons

// Ports
usb_c_width = 10;       // mm
usb_c_height = 4;       // mm
speaker_grille_width = 15;  // mm
speaker_grille_height = 6;  // mm

// LED window
led_hole_diameter = 3;  // mm

// Snap-fit clips
clip_width = 4;         // mm
clip_height = 3;        // mm
clip_depth = 1;         // mm
clip_tolerance = 0.3;   // mm (interference fit)

// =============================================
// UTILITY MODULES
// =============================================

// Rounded cube module
module rounded_cube(size, radius) {
    hull() {
        for (x = [radius, size[0] - radius])
            for (y = [radius, size[1] - radius])
                translate([x, y, 0])
                    cylinder(r=radius, h=size[2], $fn=30);
    }
}

// Screw post with hole
module screw_post(height, outer_d, inner_d) {
    difference() {
        cylinder(d=outer_d, h=height, $fn=30);
        translate([0, 0, -1])
            cylinder(d=inner_d, h=height+2, $fn=20);
    }
}

// Snap-fit clip (male)
module snap_clip_male() {
    translate([0, -clip_width/2, 0]) {
        // Base
        cube([clip_depth, clip_width, clip_height]);
        // Angled tip for insertion
        translate([clip_depth, 0, 0])
            rotate([0, -30, 0])
                cube([1, clip_width, clip_height]);
    }
}

// Snap-fit clip receptacle (female)
module snap_clip_female() {
    translate([0, -clip_width/2, 0]) {
        cube([clip_depth + clip_tolerance, clip_width + 0.5, clip_height + 0.5]);
    }
}

// =============================================
// FRONT PANEL (Display Side)
// =============================================

module front_panel() {
    difference() {
        // Main panel body
        rounded_cube([case_length, case_width, wall_thickness], corner_radius);
        
        // Display cutout
        translate([
            (case_length - display_width) / 2,
            display_offset_y,
            -1
        ])
            rounded_cube([display_width, display_height, wall_thickness + 2], 1);
        
        // Screw holes at corners
        screw_positions = [
            [10, 10],
            [case_length - 10, 10],
            [10, case_width - 10],
            [case_length - 10, case_width - 10]
        ];
        
        for (pos = screw_positions) {
            translate([pos[0], pos[1], -1])
                cylinder(d=screw_hole_diameter, h=wall_thickness + 2, $fn=20);
        }
    }
    
    // Snap clip receptacles on edges
    // Left edge clips
    for (i = [0:2]) {
        translate([-clip_depth - clip_tolerance, 
                   case_width/4 + i * case_width/4, 
                   wall_thickness])
            snap_clip_female();
    }
    
    // Right edge clips
    for (i = [0:2]) {
        translate([case_length + clip_tolerance, 
                   case_width/4 + i * case_width/4, 
                   wall_thickness])
            rotate([0, 0, 180])
                snap_clip_female();
    }
}

// =============================================
// BACK PANEL (Battery Side)
// =============================================

module back_panel() {
    difference() {
        union() {
            // Main panel
            rounded_cube([case_length, case_width, wall_thickness], corner_radius);
            
            // Screw posts
            screw_positions = [
                [10, 10],
                [case_length - 10, 10],
                [10, case_width - 10],
                [case_length - 10, case_width - 10]
            ];
            
            for (pos = screw_positions) {
                translate([pos[0], pos[1], wall_thickness])
                    screw_post(screw_post_height, screw_post_diameter, screw_hole_diameter);
            }
            
            // Battery compartment walls
            battery_x = case_length - battery_length - 10;
            battery_y = 5;
            
            // Battery holder ribs
            translate([battery_x, battery_y, wall_thickness]) {
                cube([battery_length, 2, 5]);
                translate([0, battery_diameter + battery_clearance + 2, 0])
                    cube([battery_length, 2, 5]);
            }
        }
        
        // Battery door slot
        battery_door_width = 72;
        battery_door_height = 32;
        translate([
            case_length - battery_door_width - 8,
            (case_width - battery_door_height) / 2,
            -1
        ])
            rounded_cube([battery_door_width, battery_door_height, wall_thickness + 2], 2);
        
        // Ventilation slots near speaker area
        for (i = [0:5]) {
            translate([15 + i * 3, case_width - 15, -1])
                cube([1, 10, wall_thickness + 2]);
        }
        
        // Rubber feet recesses (small dimples)
        feet_positions = [
            [15, 15],
            [case_length - 15, 15],
            [15, case_width - 15],
            [case_length - 15, case_width - 15]
        ];
        
        for (pos = feet_positions) {
            translate([pos[0], pos[1], wall_thickness - 0.5])
                cylinder(d=6, h=1, $fn=30);
        }
    }
    
    // Snap clips on edges
    // Left edge clips
    for (i = [0:2]) {
        translate([0, case_width/4 + i * case_width/4, wall_thickness])
            snap_clip_male();
    }
    
    // Right edge clips
    for (i = [0:2]) {
        translate([case_length, case_width/4 + i * case_width/4, wall_thickness])
            rotate([0, 0, 180])
                snap_clip_male();
    }
}

// =============================================
// LEFT SIDE PANEL (Power Button Side)
// =============================================

module left_side() {
    difference() {
        // Main side wall
        cube([wall_thickness, case_width, case_height]);
        
        // Power button hole
        translate([
            -1,
            case_width / 2,
            case_height / 2
        ])
            rotate([0, 90, 0])
                cylinder(d=power_button_diameter, h=wall_thickness + 2, $fn=40);
        
        // LED indicator hole
        translate([
            -1,
            case_width / 2 + 15,
            case_height / 2
        ])
            rotate([0, 90, 0])
                cylinder(d=led_hole_diameter, h=wall_thickness + 2, $fn=20);
        
        // Mounting tabs slots
        for (y = [10, case_width - 10]) {
            translate([-1, y - 2, case_height - 5])
                cube([wall_thickness + 2, 4, 6]);
        }
    }
}

// =============================================
// RIGHT SIDE PANEL (Volume Buttons Side)
// =============================================

module right_side() {
    difference() {
        // Main side wall
        cube([wall_thickness, case_width, case_height]);
        
        // Volume up button
        translate([
            -1,
            case_width / 2 - button_spacing/2,
            case_height / 2 - volume_button_height/2
        ])
            cube([wall_thickness + 2, volume_button_width, volume_button_height]);
        
        // Volume down button
        translate([
            -1,
            case_width / 2 + button_spacing/2,
            case_height / 2 - volume_button_height/2
        ])
            cube([wall_thickness + 2, volume_button_width, volume_button_height]);
        
        // Reset pinhole (access to GPIO0)
        translate([
            -1,
            case_width - 15,
            case_height / 2
        ])
            rotate([0, 90, 0])
                cylinder(d=1, h=wall_thickness + 2, $fn=10);
        
        // Mounting tabs slots
        for (y = [10, case_width - 10]) {
            translate([-1, y - 2, case_height - 5])
                cube([wall_thickness + 2, 4, 6]);
        }
    }
}

// =============================================
// TOP EDGE (Clean, no features)
// =============================================

module top_edge() {
    cube([case_length, wall_thickness, case_height]);
}

// =============================================
// BOTTOM EDGE (USB-C and Speaker)
// =============================================

module bottom_edge() {
    difference() {
        cube([case_length, wall_thickness, case_height]);
        
        // USB-C port cutout
        translate([
            (case_length - usb_c_width) / 2,
            -1,
            case_height / 2 - usb_c_height / 2
        ])
            cube([usb_c_width, wall_thickness + 2, usb_c_height]);
        
        // Speaker grille slots
        speaker_x = case_length / 4;
        for (i = [0:4]) {
            translate([
                speaker_x + i * 3,
                -1,
                case_height / 2 - speaker_grille_height / 2
            ])
                cube([1, wall_thickness + 2, speaker_grille_height]);
        }
    }
}

// =============================================
// BATTERY DOOR
// =============================================

module battery_door() {
    door_width = 70;
    door_height = 30;
    door_thickness = 2;
    
    difference() {
        // Main door body
        rounded_cube([door_width, door_height, door_thickness], 1.5);
        
        // Finger grip recess
        translate([door_width/2 - 10, door_height - 8, door_thickness - 0.8])
            hull() {
                cylinder(d=15, h=1, $fn=40);
                translate([20, 0, 0])
                    cylinder(d=15, h=1, $fn=40);
            }
    }
    
    // Sliding rail clips
    translate([5, 0, door_thickness])
        cube([2, door_height, 1.5]);
    translate([door_width - 7, 0, door_thickness])
        cube([2, door_height, 1.5]);
}

// =============================================
// POWER BUTTON CAP
// =============================================

module power_button() {
    button_height = 4;
    
    difference() {
        union() {
            // Button cap
            cylinder(d=power_button_diameter - 0.4, h=button_height, $fn=40);
            
            // Actuator stem
            translate([0, 0, -3])
                cylinder(d=3, h=3, $fn=20);
        }
        
        // Concave top for finger grip
        translate([0, 0, button_height - 0.5])
            sphere(d=10, $fn=40);
    }
}

// =============================================
// VOLUME BUTTON CAP
// =============================================

module volume_button() {
    button_depth = 4;
    
    difference() {
        union() {
            // Button cap
            cube([volume_button_width - 0.4, volume_button_height - 0.4, button_depth]);
            
            // Actuator stem
            translate([volume_button_width/2, volume_button_height/2, -3])
                cylinder(d=2, h=3, $fn=20);
        }
        
        // Tactile line across top
        translate([-1, volume_button_height/2 - 0.25, button_depth - 0.3])
            cube([volume_button_width + 2, 0.5, 0.5]);
    }
}

// =============================================
// ASSEMBLY VIEW (All Parts Together)
// =============================================

module assembly() {
    // Front panel
    color("WhiteSmoke")
        front_panel();
    
    // Back panel
    color("LightGray")
        translate([0, 0, case_height - wall_thickness])
            back_panel();
    
    // Left side
    color("DimGray")
        translate([0, 0, wall_thickness])
            left_side();
    
    // Right side
    color("DimGray")
        translate([case_length - wall_thickness, 0, wall_thickness])
            right_side();
    
    // Top edge
    color("DimGray")
        translate([wall_thickness, 0, wall_thickness])
            rotate([0, 0, 0])
                top_edge();
    
    // Bottom edge
    color("DimGray")
        translate([wall_thickness, case_width - wall_thickness, wall_thickness])
            bottom_edge();
    
    // Battery door (shown offset)
    color("Silver", 0.7)
        translate([
            case_length - 75,
            (case_width - 30) / 2,
            case_height + 5
        ])
            battery_door();
    
    // Power button
    color("Black")
        translate([
            -wall_thickness,
            case_width / 2,
            case_height / 2
        ])
            rotate([0, 90, 0])
                power_button();
    
    // Volume buttons
    color("Black") {
        translate([
            case_length,
            case_width / 2 - button_spacing/2 + volume_button_width/2,
            case_height / 2
        ])
            rotate([0, 90, 0])
                rotate([0, 0, 90])
                    volume_button();
        
        translate([
            case_length,
            case_width / 2 + button_spacing/2 + volume_button_width/2,
            case_height / 2
        ])
            rotate([0, 90, 0])
                rotate([0, 0, 90])
                    volume_button();
    }
    
    // Display representation (transparent)
    color("Navy", 0.3)
        translate([
            (case_length - display_width) / 2,
            display_offset_y,
            -lcd_thickness
        ])
            cube([display_width, display_height, lcd_thickness]);
}

// =============================================
// RENDER SELECTED PART
// =============================================

if (part_to_render == "front_panel") {
    front_panel();
} else if (part_to_render == "back_panel") {
    back_panel();
} else if (part_to_render == "left_side") {
    left_side();
} else if (part_to_render == "right_side") {
    right_side();
} else if (part_to_render == "top_edge") {
    top_edge();
} else if (part_to_render == "bottom_edge") {
    bottom_edge();
} else if (part_to_render == "battery_door") {
    battery_door();
} else if (part_to_render == "power_button") {
    power_button();
} else if (part_to_render == "volume_button") {
    volume_button();
} else if (part_to_render == "assembly") {
    assembly();
} else {
    echo("ERROR: Invalid part_to_render value!");
    echo("Valid options: front_panel, back_panel, left_side, right_side, battery_door, power_button, volume_button, assembly");
}

// =============================================
// PRINT NOTES
// =============================================

// Print settings for best results:
// - Layer height: 0.2mm
// - Infill: 20%
// - Walls: 3 perimeters
// - Support: Only for front_panel display area overhang
// - Material: PETG recommended (PLA for prototyping)
