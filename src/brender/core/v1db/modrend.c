/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "modrend.h"

#include "dbsetup.h"

#include "brender/br_inline_funcs.h"

// GLOBAL: CARMA2_HW 0x00665090
// GLOBAL: CARMA2_SW 0x0065f828
// GLOBAL: CARMA2_CHEAT 0x0066c948
render_style_cbfn RenderStyleCalls[] = {
    renderFaces,                /* BR_RSTYLE_DEFAULT			*/
    nullRender,                 /* BR_RSTYLE_NONE				*/
    renderPoints,               /* BR_RSTYLE_POINTS				*/
    renderEdges,                /* BR_RSTYLE_EDGES				*/
    renderFaces,                /* BR_RSTYLE_FACES				*/
    boundingBoxRenderPoints,    /* BR_RSTYLE_BOUNDING_POINTS	*/
    boundingBoxRenderEdges,     /* BR_RSTYLE_BOUNDING_EDGES		*/
    boundingBoxRenderFaces,     /* BR_RSTYLE_BOUNDING_FACES		*/
};

// GLOBAL: CARMA2_HW 0x00664e98
// GLOBAL: CARMA2_SW 0x0065f630
// GLOBAL: CARMA2_CHEAT 0x0066c750
v11face bounds_faces[] = {
    { { 5, 6, 7 }, { 0, 13, 14 }, { { 1.0f, 0.0f, 0.0f, 1.0f } } },
    { { 5, 4, 6 }, { 3, 4, 0 }, { { 1.0f, 0.0f, 0.0f, 1.0f } } },
    { { 7, 6, 2 }, { 13, 6, 0 }, { { 0.0f, 1.0f, 0.0f, 1.0f } } },
    { { 7, 2, 3 }, { 0, 5, 16 }, { { 0.0f, 1.0f, 0.0f, 1.0f } } },
    { { 1, 5, 7 }, { 11, 14, 0 }, { { 0.0f, 0.0f, 1.0f, 1.0f } } },
    { { 1, 7, 3 }, { 0, 16, 12 }, { { 0.0f, 0.0f, 1.0f, 1.0f } } },
    { { 3, 0, 1 }, { 0, 8, 12 }, { { -1.0f, 0.0f, 0.0f, 1.0f } } },
    { { 3, 2, 0 }, { 5, 1, 0 }, { { -1.0f, 0.0f, 0.0f, 1.0f } } },
    { { 1, 0, 4 }, { 8, 9, 0 }, { { 0.0f, -1.0f, 0.0f, 1.0f } } },
    { { 1, 4, 5 }, { 0, 3, 11 }, { { 0.0f, -1.0f, 0.0f, 1.0f } } },
    { { 0, 6, 4 }, { 0, 4, 9 }, { { 0.0f, 0.0f, -1.0f, 1.0f } } },
    { { 0, 2, 6 }, { 1, 6, 0 }, { { 0.0f, 0.0f, -1.0f, 1.0f } } },
};

// GLOBAL: CARMA2_HW 0x006ad4f0
// GLOBAL: CARMA2_SW 0x006a6c78
// GLOBAL: CARMA2_CHEAT 0x006b4b80
br_colour bounds_colours[12] = { 0 };

// GLOBAL: CARMA2_HW 0x00664d98
// GLOBAL: CARMA2_SW 0x0065f530
// GLOBAL: CARMA2_CHEAT 0x0066c650
fmt_vertex bounds_vertices[] = {
    { { { -1.0f, -1.0f, -1.0f } }, { { 0.0f, 0.0f } }, { { -0.666f, -0.333f, -0.666f } } },
    { { { -1.0f, -1.0f, 1.0f } }, { { 0.0f, 0.0f } }, { { -0.333f, -0.666f, 0.666f } } },
    { { { -1.0f, 1.0f, -1.0f } }, { { 0.0f, 1.0f } }, { { -0.408f, 0.816f, -0.408f } } },
    { { { -1.0f, 1.0f, 1.0f } }, { { 0.0f, 1.0f } }, { { -0.816f, 0.408f, 0.408f } } },
    { { { 1.0f, -1.0f, -1.0f } }, { { 1.0f, 0.0f } }, { { 0.408f, -0.816f, -0.408f } } },
    { { { 1.0f, -1.0f, 1.0f } }, { { 1.0f, 0.0f } }, { { 0.816f, -0.408f, 0.408f } } },
    { { { 1.0f, 1.0f, -1.0f } }, { { 1.0f, 1.0f } }, { { 0.666f, 0.333f, -0.666f } } },
    { { { 1.0f, 1.0f, 1.0f } }, { { 1.0f, 1.0f } }, { { 0.333f, 0.666f, 0.666f } } },
};

// GLOBAL: CARMA2_HW 0x00664fe8
// GLOBAL: CARMA2_SW 0x0065f780
// GLOBAL: CARMA2_CHEAT 0x0066c8a0
v11group bounds_face_groups[] = {
    { NULL, bounds_faces, {(void*)bounds_colours}, NULL, bounds_vertices, bounds_colours, NULL, BR_ASIZE(bounds_faces), BR_ASIZE(bounds_vertices), 18 },
};

// GLOBAL: CARMA2_HW 0x00665010
// GLOBAL: CARMA2_SW 0x0065f7a8
// GLOBAL: CARMA2_CHEAT 0x0066c8c8
v11model bounds_prepared = {
    0, 0, BR_ASIZE(bounds_face_groups), { { 0 } }, bounds_face_groups,
};


// GLOBAL: CARMA2_HW 0x00665030
// GLOBAL: CARMA2_SW 0x0065f7c8
// GLOBAL: CARMA2_CHEAT 0x0066c8e8
br_model bounds_model = {
    0,
    "Bounds",
    NULL,
    NULL,
    0,
    0,
    { { 0.f, 0.f, 0.f } },
    0,
    NULL,
    NULL,
    0,
    0.f,
    { { { 0.f, 0.f, 0.f } }, { { 0.f, 0.f, 0.f } } },
    &bounds_prepared,
    NULL,
    0,
    NULL,
};

// FUNCTION: CARMA2_HW 0x00525fc0
// FUNCTION: CARMA2_SW 0x00521660
// FUNCTION: CARMA2_CHEAT 0x0052bbb0
void C2_HOOK_STDCALL renderFaces(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {
    // br_geometry_stored* stored_geometry;
    // br_geometry_v1_model* v1_model;

    if (model->stored != NULL) {
        // stored_geometry = (br_geometry_stored*)model->stored;
        if (on_screen == BRT_ACCEPT) {
            ((br_geometry_stored*)model->stored)->dispatch->_renderOnScreen((br_geometry_stored*)model->stored, v1db.renderer);
        } else {
            ((br_geometry_stored*)model->stored)->dispatch->_render((br_geometry_stored*)model->stored, v1db.renderer);
        }
    } else if (model->prepared != NULL) {
        // v1_model = (br_geometry_v1_model*)v1db.format_model;
        if (on_screen == BRT_ACCEPT) {
            ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderOnScreenF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_TRIANGLE);
        } else {
            ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_TRIANGLE);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00526040
// FUNCTION: CARMA2_SW 0x005216e0
// FUNCTION: CARMA2_CHEAT 0x0052bc30
void C2_HOOK_STDCALL renderEdges(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

    if (on_screen == BRT_ACCEPT) {
        ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderOnScreenF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_LINE);
    } else {
        ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_LINE);
    }
}

// FUNCTION: CARMA2_HW 0x00526090
// FUNCTION: CARMA2_SW 0x00521730
// FUNCTION: CARMA2_CHEAT 0x0052bc80
void C2_HOOK_STDCALL renderPoints(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {
    if (on_screen == BRT_ACCEPT) {
        ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderOnScreenF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_POINT);
    } else {
        ((br_geometry_v1_model*)v1db.format_model)->dispatch->_renderF((br_geometry_v1_model*)v1db.format_model, v1db.renderer, model->prepared, material->stored, BRT_POINT);
    }
}

// FUNCTION: CARMA2_HW 0x005260e0
// FUNCTION: CARMA2_SW 0x00521780
// FUNCTION: CARMA2_CHEAT 0x0052bcd0
void C2_HOOK_STDCALL nullRender(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

}

// FUNCTION: CARMA2_HW 0x00526150
// FUNCTION: CARMA2_SW 0x005217f0
// FUNCTION: CARMA2_CHEAT 0x0052bd40
br_model* C2_HOOK_STDCALL makeMeshFromBounds(br_bounds* b) {
    int i;

    // 1. Modify vertex points
    BrVector3Set(&bounds_vertices[0].p, b->min.v[0], b->min.v[1], b->min.v[2]);
    BrVector3Set(&bounds_vertices[1].p, b->min.v[0], b->min.v[1], b->max.v[2]);
    BrVector3Set(&bounds_vertices[2].p, b->min.v[0], b->max.v[1], b->min.v[2]);
    BrVector3Set(&bounds_vertices[3].p, b->min.v[0], b->max.v[1], b->max.v[2]);
    BrVector3Set(&bounds_vertices[4].p, b->max.v[0], b->min.v[1], b->min.v[2]);
    BrVector3Set(&bounds_vertices[5].p, b->max.v[0], b->min.v[1], b->max.v[2]);
    BrVector3Set(&bounds_vertices[6].p, b->max.v[0], b->max.v[1], b->min.v[2]);
    BrVector3Set(&bounds_vertices[7].p, b->max.v[0], b->max.v[1], b->max.v[2]);

    // 2. Modify d in the face equation (a*x+b*y+c*y+d=0)
    for (i = 0; i < 3; i++) {
        bounds_faces[2 * i + 0].eqn.v[3] = bounds_faces[2 * i + 1].eqn.v[3] = b->max.v[i];
        bounds_faces[2 * i + 6].eqn.v[3] = bounds_faces[2 * i + 7].eqn.v[3] = -b->min.v[i];
    }

    // 3. Copy bounds
    bounds_model.bounds = *b;

    return &bounds_model;
}

// FUNCTION: CARMA2_HW 0x005260f0
// FUNCTION: CARMA2_SW 0x00521790
// FUNCTION: CARMA2_CHEAT 0x0052bce0
void C2_HOOK_STDCALL boundingBoxRenderPoints(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

    renderPoints(actor, makeMeshFromBounds(&model->bounds), material, render_data, style, on_screen);
}

// FUNCTION: CARMA2_HW 0x00526270
// FUNCTION: CARMA2_SW 0x00521910
// FUNCTION: CARMA2_CHEAT 0x0052be60
void C2_HOOK_STDCALL boundingBoxRenderEdges(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

    renderEdges(actor, makeMeshFromBounds(&model->bounds), material, render_data, style, on_screen);
}

// FUNCTION: CARMA2_HW 0x005262d0
// FUNCTION: CARMA2_SW 0x00521970
// FUNCTION: CARMA2_CHEAT 0x0052bec0
void C2_HOOK_STDCALL boundingBoxRenderFaces(br_actor* actor, br_model* model, br_material* material, void* render_data, br_uint_8 style, int on_screen) {

    renderFaces(actor, makeMeshFromBounds(&model->bounds), material, render_data, style, on_screen);
}
